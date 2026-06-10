// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.content.Intent
import android.os.Bundle
import kotlin.time.Duration.Companion.milliseconds
import androidx.activity.OnBackPressedCallback
import androidx.appcompat.app.AppCompatActivity
import androidx.fragment.app.Fragment
import androidx.lifecycle.lifecycleScope
import androidx.viewpager2.adapter.FragmentStateAdapter
import com.example.wake_on_esp.databinding.ActivityMainBinding
import com.google.android.material.tabs.TabLayoutMediator
import kotlinx.coroutines.Job
import kotlinx.coroutines.delay
import kotlinx.coroutines.isActive
import kotlinx.coroutines.launch

// MainActivity главная Activity, содержит ViewPager и управляет циклом автообновления данных
class MainActivity : AppCompatActivity() {

    private lateinit var binding: ActivityMainBinding

    var lastStatus: EspRepository.StatusData? = null     // Хранит последние данные о статусе ПК
    var lastInfo: EspRepository.InfoData? = null    // Хранит последние данные об ESP

    enum class ConnectionState { CONNECTING, CONNECTED, DISCONNECTED }  // Состояния сетевого подключения

    private var connectionState = ConnectionState.CONNECTING    // Текущее состояние подключения

    private var autoRefreshJob: Job? = null // Job для фонового обновления данных

    // onCreate инициализирует UI, проверяет настройки и запускает автообновление
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        // Если приложение не настроено, перенаправляет на экран настройки
        if (!Prefs.isConfigured(this)) {
            startActivity(Intent(this, SetupActivity::class.java))
            finish()
            return
        }

        binding = ActivityMainBinding.inflate(layoutInflater)
        setContentView(binding.root)

        setupBackButton()
        setupViewPager()
        updateConnectionStatus(ConnectionState.CONNECTING)
        startAutoRefresh()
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

    // setupViewPager настраивает ViewPager с фрагментами и привязывает к нему TabLayout
    private fun setupViewPager() {
        val fragments = listOf(
            ControlFragment(),
            InfoFragment(),
            SettingsFragment()
        )

        binding.viewPager.adapter = object : FragmentStateAdapter(this) {
            override fun getItemCount() = fragments.size
            override fun createFragment(position: Int): Fragment = fragments[position]
        }

        binding.viewPager.isUserInputEnabled = false    // Отключает свайп между табами

        TabLayoutMediator(binding.tabLayout, binding.viewPager) { tab, position ->
            tab.text = when (position) {
                0 -> "Управление"
                1 -> "Информация"
                2 -> "Настройки"
                else -> ""
            }
        }.attach()
    }

    // startAutoRefresh запускает корутину для автообновления данных с интервалом
    private fun startAutoRefresh() {
        autoRefreshJob?.cancel()
        autoRefreshJob = lifecycleScope.launch {
            while (isActive) {
                performRefresh()
                delay(1000.milliseconds)    // Интервал обновления
            }
        }
    }

    // performRefresh выполняет один цикл запроса данных в зависимости от активного таба
    private suspend fun performRefresh() {
        try {
            val repo = EspRepository(this@MainActivity)
            val activeTab = binding.viewPager.currentItem

            // Обновляет только те данные, которые нужны для текущего экрана
            when (activeTab) {
                0 -> {
                    // Таб "Управление" — только статус
                    lastStatus = repo.getStatus()
                    notifyControlFragment()
                }

                1 -> {
                    // Таб "Информация" — статус + инфо
                    lastStatus = repo.getStatus()
                    lastInfo = repo.getInfo()
                    notifyControlFragment()
                    notifyInfoFragment()
                }

                else -> {
                    // Таб "Настройки" — только статус для индикатора связи
                    lastStatus = repo.getStatus()
                }
            }

            if (connectionState != ConnectionState.CONNECTED) {
                connectionState = ConnectionState.CONNECTED
                updateConnectionStatus(ConnectionState.CONNECTED)
            }

        } catch (_: Exception) {
            lastStatus = null

            if (connectionState != ConnectionState.DISCONNECTED) {
                connectionState = ConnectionState.DISCONNECTED
                updateConnectionStatus(ConnectionState.DISCONNECTED)
            }

            notifyControlFragment()
            notifyInfoFragment()

            delay(2000.milliseconds)    // Пауза перед следующей попыткой после ошибки

            if (connectionState == ConnectionState.DISCONNECTED) {
                connectionState = ConnectionState.CONNECTING
                updateConnectionStatus(ConnectionState.CONNECTING)
            }
        }
    }

    // refreshStatus перезапускает цикл обновления, используется после смены настроек
    fun refreshStatus() {
        autoRefreshJob?.cancel()
        connectionState = ConnectionState.CONNECTING
        updateConnectionStatus(ConnectionState.CONNECTING)
        startAutoRefresh()
    }

    // updateConnectionStatus обновляет UI-индикатор состояния подключения в тулбаре
    private fun updateConnectionStatus(state: ConnectionState) {
        runOnUiThread {
            when (state) {
                ConnectionState.CONNECTING -> {
                    binding.tvConnectionStatus.text = "● Соединение..."
                    binding.tvConnectionStatus.setTextColor(getColor(R.color.warning_yellow))
                }

                ConnectionState.CONNECTED -> {
                    binding.tvConnectionStatus.text = "● Подключено"
                    binding.tvConnectionStatus.setTextColor(getColor(R.color.online_green))
                }

                ConnectionState.DISCONNECTED -> {
                    binding.tvConnectionStatus.text = "● Нет связи"
                    binding.tvConnectionStatus.setTextColor(getColor(R.color.offline_red))
                }
            }
        }
    }

    // notifyControlFragment уведомляет фрагмент ControlFragment о новых данных
    private fun notifyControlFragment() {
        runOnUiThread {
            supportFragmentManager.fragments
                .filterIsInstance<ControlFragment>()
                .firstOrNull()
                ?.onStatusUpdated()
        }
    }

    // notifyInfoFragment уведомляет фрагмент InfoFragment о новых данных
    private fun notifyInfoFragment() {
        runOnUiThread {
            supportFragmentManager.fragments
                .filterIsInstance<InfoFragment>()
                .firstOrNull()
                ?.onInfoUpdated(lastInfo)
        }
    }

    // onDestroy останавливает корутину автообновления при уничтожении Activity
    override fun onDestroy() {
        super.onDestroy()
        autoRefreshJob?.cancel()
    }
}