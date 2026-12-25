#include "app.h"
#include <math.h>

#define WHITE SSD1306_WHITE
#define BLACK SSD1306_BLACK

int uiTextW(const char* s, uint8_t size) { return (int)strlen(s) * 6 * size; }

void uiTextCenter(const char* s, int cx, int y, uint8_t size) {
  oled.setTextSize(size);
  oled.setTextColor(WHITE);
  oled.setCursor(cx - uiTextW(s, size) / 2, y);
  oled.print(s);
}

void uiTextRight(const char* s, int xr, int y, uint8_t size) {
  oled.setTextSize(size);
  oled.setTextColor(WHITE);
  oled.setCursor(xr - uiTextW(s, size), y);
  oled.print(s);
}

// Ikon baterai 18x8. pct < 0 / tidak ada divider -> garis putus-putus.
void uiBattery(int x, int y, int pct, bool present) {
  oled.drawRect(x, y, 16, 8, WHITE);
  oled.fillRect(x + 16, y + 2, 2, 4, WHITE);
  if (!present) {
    oled.drawFastHLine(x + 4, y + 4, 8, WHITE);
    return;
  }
  bool blinkOff = (pct <= 15) && ((millis() / 500) % 2);
  int w = (pct * 12) / 100;
  if (pct > 0 && w < 1) w = 1;
  if (!blinkOff && w > 0) oled.fillRect(x + 2, y + 2, w, 4, WHITE);
}

static void heartShape(int cx, int cy, int r, uint16_t col) {
  int ly = cy - r / 2;
  oled.fillCircle(cx - r, ly, r, col);
  oled.fillCircle(cx + r, ly, r, col);
  oled.fillTriangle(cx - 2 * r, ly + 1, cx + 2 * r, ly + 1, cx, ly + (5 * r) / 2, col);
}

// Hati. fill=false -> hanya garis tepi. Lebar total 4r, tinggi ~3r.
void uiHeart(int cx, int cy, int r, bool fill) {
  heartShape(cx, cy, r, WHITE);
  if (!fill && r >= 4) heartShape(cx, cy + 1, r - 2, BLACK);
}

void uiDegree(int x, int y) { oled.drawCircle(x + 1, y + 1, 1, WHITE); }

static void cloudShape(int x, int y, uint16_t col, int grow) {
  oled.fillCircle(x + 5, y + 9, 3 + grow, col);
  oled.fillCircle(x + 9, y + 7, 4 + grow, col);
  oled.fillCircle(x + 12, y + 10, 3 + grow, col);
  oled.fillRect(x + 5, y + 10 - grow, 8, 4 + grow, col);
}

static void sunShape(int cx, int cy, int r, int rayIn, int rayOut) {
  oled.fillCircle(cx, cy, r, WHITE);
  for (int k = 0; k < 8; k++) {
    float a = k * 0.785398f;
    oled.drawLine(cx + (int)roundf(rayIn * cosf(a)), cy + (int)roundf(rayIn * sinf(a)),
                  cx + (int)roundf(rayOut * cosf(a)), cy + (int)roundf(rayOut * sinf(a)), WHITE);
  }
}

// Ikon cuaca 16x16
void uiWeatherIcon(int x, int y, WeatherIcon ic) {
  switch (ic) {
    case WI_SUN:
      sunShape(x + 8, y + 8, 3, 5, 7);
      break;
    case WI_PARTLY:
      sunShape(x + 5, y + 5, 2, 4, 5);
      cloudShape(x + 1, y + 1, BLACK, 1);
      cloudShape(x + 1, y + 1, WHITE, 0);
      break;
    case WI_CLOUD:
      cloudShape(x, y + 1, WHITE, 0);
      break;
    case WI_FOG:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawFastHLine(x + 2, y + 12, 12, WHITE);
      oled.drawFastHLine(x + 4, y + 15, 10, WHITE);
      break;
    case WI_RAIN:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawLine(x + 5, y + 12, x + 4, y + 15, WHITE);
      oled.drawLine(x + 9, y + 12, x + 8, y + 15, WHITE);
      oled.drawLine(x + 13, y + 12, x + 12, y + 15, WHITE);
      break;
    case WI_STORM:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawLine(x + 9, y + 11, x + 6, y + 14, WHITE);
      oled.drawLine(x + 6, y + 14, x + 10, y + 14, WHITE);
      oled.drawLine(x + 10, y + 14, x + 7, y + 17, WHITE);
      break;
    case WI_SNOW:
      cloudShape(x, y - 2, WHITE, 0);
      oled.fillRect(x + 4, y + 12, 2, 2, WHITE);
      oled.fillRect(x + 8, y + 14, 2, 2, WHITE);
      oled.fillRect(x + 12, y + 12, 2, 2, WHITE);
      break;
  }
}

void uiProgress(int x, int y, int w, int h, float frac) {
  if (frac < 0) frac = 0;
  if (frac > 1) frac = 1;
  oled.drawRect(x, y, w, h, WHITE);
  int fw = (int)((w - 2) * frac);
  if (fw > 0) oled.fillRect(x + 1, y + 1, fw, h - 2, WHITE);
}

// ---------------- Toast singkat di bawah layar ----------------
static char toastMsg[32] = "";
static uint32_t toastUntil = 0;

void uiToast(const char* msg, uint16_t ms) {
  strncpy(toastMsg, msg, sizeof(toastMsg) - 1);
  toastMsg[sizeof(toastMsg) - 1] = 0;
  toastUntil = millis() + ms;
}

bool uiToastActive() { return (int32_t)(toastUntil - millis()) > 0; }

void uiToastDraw() {
  if (!uiToastActive()) return;
  int w = uiTextW(toastMsg) + 12;
  if (w > 128) w = 128;
  int x = (128 - w) / 2;
  oled.fillRoundRect(x, 49, w, 14, 4, BLACK);
  oled.drawRoundRect(x, 49, w, 14, 4, WHITE);
  oled.setTextSize(1);
  oled.setTextColor(WHITE);
  oled.setCursor(x + 6, 52);
  oled.print(toastMsg);
}
