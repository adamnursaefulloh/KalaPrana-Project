#include "app.h"
#include <math.h>

// LAYAR 2 - Detak jantung
//  sentuh 1x : mulai / batalkan     sentuh 2x : riwayat

static bool historyView = false;

static void enter() { historyView = false; }

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    historyView = false;
    if (hr.state == HR_MEASURING) { hrCancel(); soundPlay(SND_OFF); }
    else { hrStart(); if (hr.state == HR_MEASURING) soundPlay(SND_START); else soundPlay(SND_FAIL); }
  } else if (in.touch == TE_TAP2 && hr.state != HR_MEASURING) {
    historyView = !historyView;
    soundPlay(SND_CLICK);
  }
}

// ukuran denyut: membesar sebentar setiap detak
static int beatBump() {
  uint32_t dt = millis() - hr.beatAt;
  if (hr.beatAt == 0 || dt > 260) return 0;
  return dt < 90 ? 2 : (dt < 170 ? 1 : 0);
}

// hati yang berdenyut pelan mengikuti BPM (dipakai saat diam / hasil)
static int idleBump(int bpm) {
  uint32_t period = 60000UL / (bpm > 0 ? bpm : 60);
  uint32_t ph = millis() % period;
  return ph < 100 ? 2 : (ph < 200 ? 1 : 0);
}

static void drawWave(int top, int bottom) {
  int mid = (top + bottom) / 2;
  int amp = (bottom - top) / 2;
  int px = 0, py = mid;
  for (int i = 0; i < HR_WAVE_N; i++) {
    int idx = (hr.waveHead + i) % HR_WAVE_N;           // tertua -> terbaru
    int y = mid - (hr.wave[idx] * amp) / 20;
    int x = i * 2;
    if (i > 0) oled.drawLine(px, py, x, y, SSD1306_WHITE);
    px = x; py = y;
  }
  oled.drawLine(px, py, 127, py, SSD1306_WHITE);
}

static const char* statusText(int bpm) {
  if (bpm < 60) return "Rendah";
  if (bpm <= 100) return "Normal";
  return "Tinggi";
}

static void drawHistory() {
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("RIWAYAT BPM");
  oled.drawFastHLine(0, 9, 128, SSD1306_WHITE);

  int n = hr.histCount;
  if (n == 0 && cfg.lastBpm > 0) {                      // tampilkan hasil tersimpan
    hr.histBpm[0] = cfg.lastBpm;
    hr.histEpoch[0] = cfg.lastBpmEpoch;
    hr.histCount = n = 1;
  }
  if (n == 0) { uiTextCenter("Belum ada riwayat", 64, 30); return; }

  for (int i = 0; i < n; i++) {
    time_t e = (time_t)hr.histEpoch[i];
    struct tm tb;
    localtime_r(&e, &tb);
    char b[24];
    int y = 13 + i * 10;
    snprintf(b, sizeof(b), "%02d:%02d", tb.tm_hour, tb.tm_min);
    oled.setCursor(0, y);
    oled.print(b);
    snprintf(b, sizeof(b), "%3d", hr.histBpm[i]);
    oled.setCursor(40, y);
    oled.print(b);
    int w = (hr.histBpm[i] * 56) / 160;                 // batang: 160 BPM = penuh
    if (w > 56) w = 56;
    oled.fillRect(66, y + 1, w, 6, SSD1306_WHITE);
  }
}

static void draw() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);

  if (historyView && hr.state != HR_MEASURING) { drawHistory(); return; }

  char b[24];
  switch (hr.state) {
    case HR_IDLE: {
      uiTextCenter("DETAK JANTUNG", 64, 0);
      oled.drawFastHLine(0, 9, 128, SSD1306_WHITE);
      uiHeart(22, 32, 8 + idleBump(cfg.lastBpm) / 2, false);
      oled.setCursor(46, 18); oled.print("Tempel sensor");
      oled.setCursor(46, 28); oled.print("ke kulit lalu");
      oled.setCursor(46, 38); oled.print("sentuh layar");
      if (cfg.lastBpm > 0) snprintf(b, sizeof(b), "Terakhir: %d BPM", cfg.lastBpm);
      else snprintf(b, sizeof(b), "Belum ada data");
      uiTextCenter(b, 64, 55);
      break;
    }
    case HR_MEASURING: {
      float el = (millis() - hr.startMs) / (float)HR_TIMEOUT_MS;
      oled.setCursor(0, 0);
      oled.print("MENGUKUR");
      snprintf(b, sizeof(b), "%lus", (unsigned long)((HR_TIMEOUT_MS - (millis() - hr.startMs)) / 1000));
      uiTextRight(b, 128, 0);
      uiProgress(0, 10, 128, 4, el);

      uiHeart(18, 30, 6 + beatBump(), true);
      if (hr.live > 0) {
        snprintf(b, sizeof(b), "%d", hr.live);
        oled.setTextSize(3);
        oled.setCursor(46, 18);
        oled.print(b);
        oled.setTextSize(1);
        oled.setCursor(46 + (int)strlen(b) * 18 + 4, 32);
        oled.print("BPM");
      } else {
        oled.setCursor(46, 22);
        oled.print(hr.contact ? "Diam & tunggu" : "Tempel sensor");
        int dots = (millis() / 400) % 4;
        oled.setCursor(46, 33);
        for (int i = 0; i < dots; i++) oled.print(".");
      }
      oled.drawFastHLine(0, 42, 128, SSD1306_WHITE);
      if (hr.contact) drawWave(44, 63);
      else if ((millis() / 500) % 2) uiTextCenter("tempel ke kulit", 64, 50);
      break;
    }
    case HR_RESULT: {
      uiHeart(18, 28, 8 + idleBump(hr.result) / 2, true);
      snprintf(b, sizeof(b), "%d", hr.result);
      oled.setTextSize(4);
      oled.setCursor(46, 8);
      oled.print(b);
      oled.setTextSize(1);
      oled.setCursor(46 + (int)strlen(b) * 24 + 3, 28);
      oled.print("BPM");
      oled.setCursor(46, 44);
      oled.print(statusText(hr.result));
      uiTextCenter("1x ulang | 2x riwayat", 64, 56);
      break;
    }
    case HR_FAIL: {
      oled.drawCircle(18, 26, 12, SSD1306_WHITE);
      oled.setTextSize(3);
      oled.setCursor(13, 15);
      oled.print("!");
      oled.setTextSize(2);
      oled.setCursor(40, 12);
      oled.print("Gagal");
      oled.setTextSize(1);
      oled.setCursor(40, 32);
      oled.print(hr.failMsg);
      uiTextCenter("sentuh: coba lagi", 64, 54);
      break;
    }
  }
}

static bool busy() { return hr.state == HR_MEASURING; }

const Screen screenHeart = {"DETAK JANTUNG", enter, update, draw, 40, busy};
