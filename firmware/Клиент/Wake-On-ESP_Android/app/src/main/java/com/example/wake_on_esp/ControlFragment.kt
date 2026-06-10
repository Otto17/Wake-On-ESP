// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import android.widget.Toast
import androidx.core.content.ContextCompat
import androidx.fragment.app.Fragment
import androidx.lifecycle.lifecycleScope
import com.example.wake_on_esp.databinding.FragmentControlBinding
import com.google.android.material.dialog.MaterialAlertDialogBuilder
import kotlinx.coroutines.launch
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

// ControlFragment отображает статус ПК, температуру и кнопки управления питанием
class ControlFragment : Fragment() {

    private var _binding: FragmentControlBinding? = null
    private val binding get() = _binding!!

    private val clockHandler = Handler(Looper.getMainLooper())
    private val clockRunnable = object : Runnable {
        override fun run() {
            updateClock()
            clockHandler.postDelayed(this, 1000)    // Обновляет каждую секунду
        }
    }

    // onCreateView создаёт и возвращает View для фрагмента
    override fun onCreateView(
        inflater: LayoutInflater, container: ViewGroup?, savedInstanceState: Bundle?
    ): View {
        _binding = FragmentControlBinding.inflate(inflater, container, false)
        return binding.root
    }

    // onViewCreated инициализирует UI и назначает обработчики событий
    override fun onViewCreated(view: View, savedInstanceState: Bundle?) {
        super.onViewCreated(view, savedInstanceState)

        onStatusUpdated()

        binding.btnPower.setOnClickListener {
            sendPowerCommand()
        }

        binding.btnForceOff.setOnClickListener {
            showForceOffConfirmation()
        }
    }

    // onResume запускает обновление часов при отображении фрагмента
    override fun onResume() {
        super.onResume()
        clockHandler.post(clockRunnable)
    }

    // onPause останавливает обновление часов при уходе с фрагмента
    override fun onPause() {
        super.onPause()
        clockHandler.removeCallbacks(clockRunnable)
    }

    // updateClock обновляет UI с текущим временем
    private fun updateClock() {
        val b = _binding ?: return
        val sdf = SimpleDateFormat("HH:mm:ss", Locale.getDefault())
        b.tvLastUpdate.text = sdf.format(Date())
    }

    // onStatusUpdated обновляет UI в соответствии с последним полученным статусом ПК от ESP
    fun onStatusUpdated() {
        val b = _binding ?: return
        val mainActivity = activity as? MainActivity ?: return
        val status = mainActivity.lastStatus

        if (status == null) {
            setStatusUnknown()
            b.tvTemp.text = getString(R.string.no_sensor)
            b.btnPower.backgroundTintList =
                ContextCompat.getColorStateList(requireContext(), R.color.btn_power_on)
            b.btnPower.setTextColor(
                ContextCompat.getColor(requireContext(), R.color.btn_power_on_text)
            )
            b.btnPower.text = getString(R.string.btn_power_on)
        } else {
            if (status.pcOn) {
                setStatusOnline()
                b.btnPower.text = getString(R.string.btn_power_off)
                b.btnPower.backgroundTintList =
                    ContextCompat.getColorStateList(requireContext(), R.color.btn_power_off)
                b.btnPower.setTextColor(
                    ContextCompat.getColor(requireContext(), R.color.btn_power_off_text)
                )
            } else {
                setStatusOffline()
                b.btnPower.text = getString(R.string.btn_power_on)
                b.btnPower.backgroundTintList =
                    ContextCompat.getColorStateList(requireContext(), R.color.btn_power_on)
                b.btnPower.setTextColor(
                    ContextCompat.getColor(requireContext(), R.color.btn_power_on_text)
                )
            }

            if (status.temp != null) {
                b.tvTemp.text = getString(R.string.temp_format, status.temp)
                b.layoutTemp.visibility = View.VISIBLE
            } else {
                b.tvTemp.text = "—"
                b.layoutTemp.visibility = View.VISIBLE
            }
        }
    }

    // setStatusOnline устанавливает UI в состояние "ПК включён" (зелёный индикатор)
    private fun setStatusOnline() {
        binding.layoutStatusBadge.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_status_online)
        binding.viewStatusDot.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_dot_online)
        binding.tvStatusText.text = getString(R.string.status_online)
        binding.tvStatusText.setTextColor(
            ContextCompat.getColor(requireContext(), R.color.online_green)
        )
    }

    // setStatusOffline устанавливает UI в состояние "ПК выключен" (красный индикатор)
    private fun setStatusOffline() {
        binding.layoutStatusBadge.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_status_offline)
        binding.viewStatusDot.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_dot_offline)
        binding.tvStatusText.text = getString(R.string.status_offline)
        binding.tvStatusText.setTextColor(
            ContextCompat.getColor(requireContext(), R.color.offline_red)
        )
    }

    // setStatusUnknown устанавливает UI в состояние "Нет данных" (серый индикатор)
    private fun setStatusUnknown() {
        binding.layoutStatusBadge.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_status_unknown)
        binding.viewStatusDot.background =
            ContextCompat.getDrawable(requireContext(), R.drawable.bg_dot_unknown)
        binding.tvStatusText.text = getString(R.string.status_unknown)
        binding.tvStatusText.setTextColor(
            ContextCompat.getColor(requireContext(), R.color.text_secondary)
        )
    }

    // sendPowerCommand отправляет команду включения или выключения в зависимости от статуса
    private fun sendPowerCommand() {
        val isPcOn = (activity as? MainActivity)?.lastStatus?.pcOn
        val msg = if (isPcOn == true) "Отправка команды выключения..."
        else "Отправка команды включения..."

        setOperationLoading(true)
        lifecycleScope.launch {
            try {
                val repo = EspRepository(requireContext())
                repo.powerSwitch()
                Toast.makeText(requireContext(), msg, Toast.LENGTH_SHORT).show()
            } catch (e: Exception) {
                Toast.makeText(requireContext(), "Ошибка: ${e.message}", Toast.LENGTH_LONG).show()
            } finally {
                setOperationLoading(false)
            }
        }
    }

    // showForceOffConfirmation показывает диалог подтверждения принудительного выключения
    private fun showForceOffConfirmation() {
        MaterialAlertDialogBuilder(requireContext()).setTitle(getString(R.string.confirm_force_title))
            .setMessage(getString(R.string.confirm_force_msg))
            .setNegativeButton(getString(R.string.btn_cancel), null)
            .setPositiveButton(getString(R.string.btn_confirm)) { _, _ ->
                sendForceOff()
            }.show()
    }

    // sendForceOff отправляет команду принудительного выключения ПК
    private fun sendForceOff() {
        setOperationLoading(true)
        lifecycleScope.launch {
            try {
                val repo = EspRepository(requireContext())
                repo.forceOff()
                Toast.makeText(
                    requireContext(), "Принудительное выключение отправлено", Toast.LENGTH_SHORT
                ).show()
            } catch (e: Exception) {
                Toast.makeText(requireContext(), "Ошибка: ${e.message}", Toast.LENGTH_LONG).show()
            } finally {
                setOperationLoading(false)
            }
        }
    }

    // setOperationLoading показывает/скрывает индикатор загрузки и блокирует кнопки
    private fun setOperationLoading(loading: Boolean) {
        binding.layoutOperationStatus.visibility = if (loading) View.VISIBLE else View.GONE
        binding.btnPower.isEnabled = !loading
        binding.btnForceOff.isEnabled = !loading
    }

    // onDestroyView освобождает ресурсы View при уничтожении
    override fun onDestroyView() {
        super.onDestroyView()
        _binding = null
    }
}