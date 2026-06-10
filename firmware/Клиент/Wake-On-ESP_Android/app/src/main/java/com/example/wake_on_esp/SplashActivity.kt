// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

package com.example.wake_on_esp

import android.content.Intent
import android.os.Bundle
import kotlin.time.Duration.Companion.milliseconds
import androidx.appcompat.app.AppCompatActivity
import androidx.lifecycle.lifecycleScope
import kotlinx.coroutines.delay
import kotlinx.coroutines.launch

// SplashActivity экран-заставка, который определяет, какой экран показать следующим
@Suppress("CustomSplashScreen")
class SplashActivity : AppCompatActivity() {

    // onCreate показывает заставку и решает, какой экран запустить: настройки или главный
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_splash)

        lifecycleScope.launch {
            // Искусственная задержка, чтобы заставка не промелькнула слишком быстро
            delay(1000.milliseconds)
            val next = if (Prefs.isConfigured(this@SplashActivity)) {
                Intent(this@SplashActivity, MainActivity::class.java)
            } else {
                Intent(this@SplashActivity, SetupActivity::class.java)
            }
            startActivity(next)
            finish()
        }
    }
}