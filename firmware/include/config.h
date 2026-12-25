#pragma once
#include <Arduino.h>

#define FW_VERSION "1.0.0"

// ---------------- Pin (sesuai skematik/PCB) ----------------
#define PIN_SDA        8
#define PIN_SCL        9
#define PIN_BTN_LEFT   3    // pindah layar ke kiri
#define PIN_BTN_RIGHT  10   // pindah layar ke kanan
#define PIN_TOUCH      1    // sensor sentuh (aksi per layar)
#define PIN_BUZZER     4
#define PIN_BAT_ADC    0    // titik tengah voltage divider 2x100k

#define TOUCH_ACTIVE_LEVEL HIGH   // TTP223: HIGH saat disentuh

// ---------------- Opsi build (diatur di platformio.ini) ----------------
#ifndef HAS_BAT_DIVIDER
#define HAS_BAT_DIVIDER 1
#endif
#ifndef ENABLE_LIGHT_SLEEP
#define ENABLE_LIGHT_SLEEP 0
#endif

// ---------------- OLED ----------------
#define OLED_ADDR 0x3C
#define OLED_W    128
#define OLED_H    64

// ---------------- Baterai ----------------
#define BAT_DIVIDER_RATIO 2.0f   // 100k : 100k

// ---------------- WiFi setup (AP) ----------------
#define AP_SSID "Kalaprana"
#define AP_PASS "kalaprana"      // minimal 8 karakter
#define WEB_TIMEOUT_MS 300000UL  // web setup menutup sendiri setelah 5 menit

// ---------------- Detak jantung ----------------
#define HR_LED_BRIGHTNESS 0x3F   // naikkan kalau sinyal lemah (0x1F..0x7F)
#define HR_IR_THRESHOLD   30000  // di bawah ini dianggap tidak menempel
#define HR_TIMEOUT_MS     35000UL
#define HR_NO_CONTACT_MS  6000UL

// ---------------- Input ----------------
#define BTN_LONG_MS        900   // tahan kiri = kembali ke layar 1
#define BTN_WEB_MS         2000  // tahan kanan = web setup
#define TOUCH_HOLD_MS      600
#define TOUCH_TAP_GAP_MS   320

#define NUM_SCREENS 6
