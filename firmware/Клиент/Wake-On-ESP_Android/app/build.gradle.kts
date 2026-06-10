// Copyright (c) 2026 Otto
// License: GPL-3.0-or-later (see LICENSE)

plugins {
    alias(libs.plugins.android.application)
}

android {
    namespace = "com.example.wake_on_esp"
    compileSdk = 37 // SDK при сборке использован для Android 17 (Cinnamon Bun)

    defaultConfig {
        applicationId = "com.example.wake_on_esp"
        minSdk = 24     // Минимум Android 7.0 (Nougat)
        targetSdk = 36  // Оптимизировано под Android 16 (Baklava)
        versionCode = 1
        versionName = "5.1"
        testInstrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"
    }

    buildTypes {
        release {
            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }

    buildFeatures {
        viewBinding = true
    }
}

@Suppress("UseTomlInstead")
dependencies {
    implementation("org.bouncycastle:bcprov-jdk18on:1.80") // Реализация ChaCha20-Poly1305
    implementation(libs.androidx.core.ktx)
    implementation(libs.androidx.appcompat)
    implementation(libs.material)
    implementation(libs.androidx.activity)
    implementation(libs.androidx.constraintlayout)

    // QR-сканер
    implementation("com.journeyapps:zxing-android-embedded:4.3.0")
    implementation("com.google.zxing:core:3.5.4")

    // Coroutines
    implementation("org.jetbrains.kotlinx:kotlinx-coroutines-android:1.11.0")
    implementation("org.jetbrains.kotlinx:kotlinx-coroutines-core:1.11.0")

    // JSON
    implementation("org.json:json:20251224")

    testImplementation(libs.junit)
    androidTestImplementation(libs.androidx.junit)
    androidTestImplementation(libs.androidx.espresso.core)
}