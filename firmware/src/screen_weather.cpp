#include "app.h"
#include <math.h>

// LAYAR 4 - Jam + cuaca (tata letak seperti foto referensi)
//  sentuh 1x : perbarui jam & cuaca lewat WiFi   |   sentuh 2x : detail

static bool detail = false;

static void enter() { detail = false; }

static void showBusy(const char* l1, const char* l2) {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  uiTextCenter(l1, 64, 18, 2);
  uiTextCenter(l2, 64, 44, 1);
  oled.display();
}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    soundPlay(SND_CLICK);
    if (cfg.ssid.length() == 0) { uiToast("WiFi belum diatur", 1500); return; }
    showBusy("Memuat", "WiFi + cuaca...");
    const char* err = "";
    bool ok = netRefresh(true, &err);
    inputReset();
    if (ok) { soundPlay(SND_DONE); uiToast("Cuaca diperbarui", 1200); }
    else { soundPlay(SND_FAIL); uiToast(err[0] ? err : "Gagal", 1800); }
  } else if (in.touch == TE_TAP2) {
    detail = !detail;
    soundPlay(SND_CLICK);
  }
}

static void printTemp(int x, int y, bool withText) {
  oled.setTextSize(1);
  oled.setCursor(x, y);
  oled.print((int)roundf(tempShown(weather.temp)));
  int cx = oled.getCursorX();
  uiDegree(cx, y);
  oled.setCursor(cx + 5, y);
  oled.print(cfg.fahrenheit ? "F" : "C");
  if (withText) { oled.print(" "); oled.print(weatherText(weather.code)); }
}

static void drawMain(const struct tm& t, bool valid) {
  char b[24];
  int hh = t.tm_hour % 12;
  if (hh == 0) hh = 12;

  // jam besar 12 jam + AM/PM + detik (seperti foto)
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(3);
  oled.setCursor(2, 4);
  if (valid) snprintf(b, sizeof(b), "%02d:%02d", hh, t.tm_min);
  else snprintf(b, sizeof(b), "--:--");
  oled.print(b);

  oled.setTextSize(1);
  oled.setCursor(98, 5);
  oled.print(valid ? (t.tm_hour >= 12 ? "PM" : "AM") : "--");
  oled.setTextSize(2);
  oled.setCursor(98, 12);
  if (valid) { snprintf(b, sizeof(b), "%02d", t.tm_sec); oled.print(b); }
  else oled.print("--");

  oled.drawFastHLine(0, 29, 128, SSD1306_WHITE);

  // ikon cuaca di kanan bawah garis
  if (weather.valid) uiWeatherIcon(108, 33, weatherIcon(weather.code));

  // tanggal & cuaca
  oled.setTextSize(1);
  oled.setCursor(2, 35);
  if (valid) {
    snprintf(b, sizeof(b), "%s %02d %s", dayShort(t.tm_wday), t.tm_mday, monthShort(t.tm_mon));
    oled.print(b);
  } else oled.print("Jam belum diatur");

  if (weather.valid) printTemp(2, 46, true);
  else { oled.setCursor(2, 46); oled.print("Sentuh: ambil cuaca"); }

  oled.setCursor(2, 56);
  if (weather.valid) {
    time_t e = weather.fetched;
    struct tm tf;
    localtime_r(&e, &tf);
    snprintf(b, sizeof(b), "update %02d:%02d", tf.tm_hour, tf.tm_min);
    oled.print(b);
  } else oled.print(cfg.ssid.length() ? "belum diperbarui" : "atur WiFi di web");
}

static void drawDetail() {
  oled.setTextColor(SSD1306_WHITE);
  if (!weather.valid) {
    uiTextCenter("Belum ada data", 64, 18, 1);
    uiTextCenter("Sentuh 1x untuk ambil", 64, 32, 1);
    uiTextCenter("cuaca lewat WiFi", 64, 42, 1);
    return;
  }
  char b[24];
  oled.setTextSize(3);
  oled.setCursor(2, 4);
  int tv = (int)roundf(tempShown(weather.temp));
  snprintf(b, sizeof(b), "%d", tv);
  oled.print(b);
  int cx = oled.getCursorX();
  uiDegree(cx + 1, 6);
  oled.setCursor(cx + 6, 4);
  oled.print(cfg.fahrenheit ? "F" : "C");
  uiWeatherIcon(104, 6, weatherIcon(weather.code));

  oled.drawFastHLine(0, 29, 128, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(2, 33); oled.print(weatherText(weather.code));
  snprintf(b, sizeof(b), "Lembap %d%%", weather.hum);
  oled.setCursor(2, 43); oled.print(b);
  snprintf(b, sizeof(b), "Angin %d km/j", (int)roundf(weather.wind));
  oled.setCursor(2, 53); oled.print(b);
}

static void draw() {
  struct tm t;
  timeNow(t);
  oled.clearDisplay();
  if (detail) drawDetail();
  else drawMain(t, timeValid());
}

static bool busy() { return false; }

const Screen screenWeather = {"CUACA", enter, update, draw, 250, busy};
