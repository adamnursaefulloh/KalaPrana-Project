#include "app.h"
#include <math.h>

// LAYAR 3 - Jam analog (jarum ikut jam utama)
//  sentuh 1x : ganti gaya   |   tahan : jarum detik nyala / mati

#define W SSD1306_WHITE
#define B SSD1306_BLACK
#define TWO_PI_F 6.2831853f

static uint8_t style = 0;          // 0 tengah + tanggal, 1 kiri + digital, 2 angka besar
static bool showSec = true;
#define STYLES 3

static void enter() {}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    style = (style + 1) % STYLES;
    soundPlay(SND_CLICK);
  } else if (in.touch == TE_HOLD) {
    showSec = !showSec;
    soundPlay(showSec ? SND_ON : SND_OFF);
    uiToast(showSec ? "Detik: ON" : "Detik: OFF");
  }
}

// ujung jarum; sudut dari arah jam 12, searah jarum jam
static void tip(int cx, int cy, float ang, float len, int& x, int& y) {
  x = cx + (int)roundf(len * sinf(ang));
  y = cy - (int)roundf(len * cosf(ang));
}

static void taperedHand(int cx, int cy, float ang, float len, float halfW) {
  int x, y;
  tip(cx, cy, ang, len, x, y);
  int bx1 = cx + (int)roundf(halfW * cosf(ang)), by1 = cy + (int)roundf(halfW * sinf(ang));
  int bx2 = cx - (int)roundf(halfW * cosf(ang)), by2 = cy - (int)roundf(halfW * sinf(ang));
  oled.fillTriangle(bx1, by1, bx2, by2, x, y, W);
  oled.drawLine(cx, cy, x, y, W);
}

static void dial(int cx, int cy, int r, bool numerals) {
  oled.drawCircle(cx, cy, r, W);
  for (int i = 0; i < 12; i++) {
    float a = i * (TWO_PI_F / 12.0f);
    int len = (i % 3 == 0) ? 5 : 3;
    int x1, y1, x2, y2;
    tip(cx, cy, a, r - 1, x1, y1);
    tip(cx, cy, a, r - 1 - len, x2, y2);
    oled.drawLine(x1, y1, x2, y2, W);
  }
  if (numerals) {
    oled.setTextSize(1);
    oled.setTextColor(W);
    oled.setCursor(cx - 6, cy - r + 8);  oled.print("12");
    oled.setCursor(cx - 2, cy + r - 15); oled.print("6");
    oled.setCursor(cx + r - 14, cy - 3); oled.print("3");
    oled.setCursor(cx - r + 9, cy - 3);  oled.print("9");
  }
}

static void hands(int cx, int cy, int r, const struct tm& t, bool valid) {
  int h = valid ? t.tm_hour : 10, m = valid ? t.tm_min : 10, s = valid ? t.tm_sec : 0;
  float aS = s * (TWO_PI_F / 60.0f);
  float aM = (m + s / 60.0f) * (TWO_PI_F / 60.0f);
  float aH = ((h % 12) + m / 60.0f) * (TWO_PI_F / 12.0f);

  taperedHand(cx, cy, aH, r * 0.50f, 2.5f);
  taperedHand(cx, cy, aM, r * 0.78f, 1.6f);
  if (showSec && valid) {
    int x, y, tx, ty;
    tip(cx, cy, aS, r * 0.88f, x, y);
    tip(cx, cy, aS + 3.14159f, 5, tx, ty);
    oled.drawLine(tx, ty, x, y, W);
  }
  oled.fillCircle(cx, cy, 2, W);
  oled.drawPixel(cx, cy, B);
}

static void draw() {
  struct tm t;
  timeNow(t);
  bool valid = timeValid();
  char b[24];

  oled.clearDisplay();
  oled.setTextColor(W);

  if (style == 0) {
    dial(64, 32, 31, false);
    hands(64, 32, 31, t, valid);
    oled.setTextSize(2);
    snprintf(b, sizeof(b), valid ? "%02d" : "--", t.tm_mday);
    oled.setCursor(5, 14); oled.print(b);
    oled.setTextSize(1);
    oled.setCursor(5, 33); oled.print(valid ? monthShort(t.tm_mon) : "---");
    oled.setTextSize(1);
    oled.setCursor(99, 16); oled.print(valid ? dayShort(t.tm_wday) : "---");
    snprintf(b, sizeof(b), valid ? "%04d" : "----", t.tm_year + 1900);
    oled.setCursor(99, 28); oled.print(b);
  } else if (style == 1) {
    dial(32, 32, 30, false);
    hands(32, 32, 30, t, valid);
    snprintf(b, sizeof(b), valid ? "%02d:%02d" : "--:--", t.tm_hour, t.tm_min);
    oled.setTextSize(2);
    oled.setCursor(66, 8); oled.print(b);
    if (showSec && valid) {
      snprintf(b, sizeof(b), ":%02d", t.tm_sec);
      oled.setTextSize(1);
      oled.setCursor(108, 25); oled.print(b);
    }
    oled.setTextSize(1);
    if (valid) {
      snprintf(b, sizeof(b), "%s %02d %s", dayShort(t.tm_wday), t.tm_mday, monthShort(t.tm_mon));
      oled.setCursor(66, 42); oled.print(b);
      snprintf(b, sizeof(b), "%04d", t.tm_year + 1900);
      oled.setCursor(66, 53); oled.print(b);
    }
  } else {
    dial(64, 32, 31, true);
    hands(64, 32, 31, t, valid);
  }
}

static bool busy() { return false; }

const Screen screenAnalog = {"JAM ANALOG", enter, update, draw, 200, busy};
