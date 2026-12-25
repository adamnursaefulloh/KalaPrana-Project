#include "app.h"
#include <math.h>

// LAYAR 1 - Beranda
//  kiri atas : tanggal   | kanan atas : baterai
//  tengah    : jam besar + detik
//  bawah     : info (sentuh 1x ganti halaman info, tahan = alarm nyala/mati)

static uint8_t page = 0;
#define PAGES 4

static void enter() {}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    page = (page + 1) % PAGES;
    soundPlay(SND_CLICK);
  } else if (in.touch == TE_HOLD) {
    cfg.alarmOn = !cfg.alarmOn;
    settingsSaveAlarm();
    soundPlay(cfg.alarmOn ? SND_ON : SND_OFF);
    char b[28];
    if (cfg.alarmOn) snprintf(b, sizeof(b), "Alarm ON %02d:%02d", cfg.alarmH, cfg.alarmM);
    else snprintf(b, sizeof(b), "Alarm OFF");
    uiToast(b, 1200);
  }
}

static void printTemp(int x, int y) {
  oled.setCursor(x, y);
  oled.print((int)roundf(tempShown(weather.temp)));
  int cx = oled.getCursorX();
  uiDegree(cx, y);
  oled.setCursor(cx + 5, y);
  oled.print(cfg.fahrenheit ? "F " : "C ");
  oled.print(weatherText(weather.code));
}

static void draw() {
  struct tm t;
  timeNow(t);
  bool valid = timeValid();
  char b[32];

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);

  // --- tanggal (kiri atas)
  oled.setCursor(0, 0);
  if (valid) snprintf(b, sizeof(b), "%02d %s %04d", t.tm_mday, monthShort(t.tm_mon), t.tm_year + 1900);
  else snprintf(b, sizeof(b), "-- --- ----");
  oled.print(b);

  // --- baterai (kanan atas)
  uiBattery(110, 0, batteryPercent(), batteryPresent());
  if (batteryPresent()) {
    snprintf(b, sizeof(b), "%d%%", batteryPercent());
    uiTextRight(b, 106, 0);
  }

  // --- jam besar
  int hh = t.tm_hour;
  bool pm = hh >= 12;
  if (!cfg.h24) { hh %= 12; if (hh == 0) hh = 12; }
  if (valid) snprintf(b, sizeof(b), "%02d:%02d", hh, t.tm_min);
  else snprintf(b, sizeof(b), "--:--");
  oled.setTextSize(3);
  oled.setCursor(4, 14);
  oled.print(b);

  oled.setTextSize(2);
  oled.setCursor(100, cfg.h24 ? 22 : 25);
  if (valid) { snprintf(b, sizeof(b), "%02d", t.tm_sec); oled.print(b); }
  else oled.print("--");
  if (!cfg.h24) {
    oled.setTextSize(1);
    oled.setCursor(102, 14);
    oled.print(pm ? "PM" : "AM");
  }

  oled.drawFastHLine(4, 41, 120, SSD1306_WHITE);

  // --- info bawah
  oled.setTextSize(1);
  if (!valid) {
    oled.setCursor(0, 46);
    oled.print("Jam belum diatur");
    oled.setCursor(0, 56);
    oled.print("Tahan kanan 2 detik");
    return;
  }

  switch (page) {
    case 0:
      if (weather.valid) printTemp(0, 46);
      else { oled.setCursor(0, 46); oled.print("Cuaca: layar 4"); }
      oled.setCursor(0, 56);
      oled.print(dayLong(t.tm_wday));
      if (cfg.alarmOn) snprintf(b, sizeof(b), "ALM %02d:%02d", cfg.alarmH, cfg.alarmM);
      else snprintf(b, sizeof(b), "ALM MATI");
      uiTextRight(b, 128, 56);
      break;
    case 1:
      oled.setCursor(0, 46);
      oled.print("Detak terakhir");
      oled.setCursor(0, 56);
      if (cfg.lastBpm > 0) {
        time_t e = (time_t)cfg.lastBpmEpoch;
        struct tm tb;
        localtime_r(&e, &tb);
        snprintf(b, sizeof(b), "%d BPM  %02d:%02d", cfg.lastBpm, tb.tm_hour, tb.tm_min);
      } else snprintf(b, sizeof(b), "belum ada data");
      oled.print(b);
      break;
    case 2: {
      oled.setCursor(0, 46);
      if (batteryPresent()) snprintf(b, sizeof(b), "Baterai %.2fV", batteryVolts());
      else snprintf(b, sizeof(b), "Baterai: tanpa divider");
      oled.print(b);
      uint32_t s = millis() / 1000;
      oled.setCursor(0, 56);
      snprintf(b, sizeof(b), "Menyala %luj %lum", (unsigned long)(s / 3600), (unsigned long)((s / 60) % 60));
      oled.print(b);
      break;
    }
    default: {
      oled.setCursor(0, 46);
      int a = abs(cfg.tzMin), sg = cfg.tzMin < 0 ? '-' : '+';
      if (a % 60) snprintf(b, sizeof(b), "Zona UTC%c%d:%02d", sg, a / 60, a % 60);
      else snprintf(b, sizeof(b), "Zona UTC%c%d", sg, a / 60);
      oled.print(b);
      oled.setCursor(0, 56);
      if (cfg.ssid.length()) snprintf(b, sizeof(b), "WiFi %.15s", cfg.ssid.c_str());
      else snprintf(b, sizeof(b), "WiFi belum diatur");
      oled.print(b);
    }
  }
}

static bool busy() { return false; }

const Screen screenHome = {"BERANDA", enter, update, draw, 250, busy};
