#include "app.h"

static long lastRungKey = -1;

// Alarm berbunyi sekali per menit yang cocok.
bool alarmCheck() {
  if (!cfg.alarmOn || !timeValid()) return false;
  struct tm t;
  timeNow(t);
  if (t.tm_hour != cfg.alarmH || t.tm_min != cfg.alarmM) return false;
  long key = (long)t.tm_yday * 1440L + t.tm_hour * 60 + t.tm_min;
  if (key == lastRungKey) return false;
  lastRungKey = key;
  alarmRing();
  return true;
}

// Berbunyi sampai ada sentuhan / tombol, maksimal 60 detik.
void alarmRing() {
  oledPower(true);
  while (inputAnyDown()) { delay(10); }        // tunggu input sebelumnya dilepas
  uint32_t t0 = millis(), lastBeep = 0;
  bool blink = false;

  while (millis() - t0 < 60000UL) {
    uint32_t now = millis();
    if (now - lastBeep >= 1200) {
      lastBeep = now;
      blink = !blink;
      soundPlay(SND_ALARM);

      struct tm t;
      timeNow(t);
      char buf[8];
      snprintf(buf, sizeof(buf), "%02d:%02d", t.tm_hour, t.tm_min);
      oled.clearDisplay();
      oled.setTextColor(SSD1306_WHITE);
      if (blink) oled.fillRoundRect(8, 4, 112, 24, 6, SSD1306_WHITE);
      else       oled.drawRoundRect(8, 4, 112, 24, 6, SSD1306_WHITE);
      oled.setTextSize(2);
      oled.setTextColor(blink ? SSD1306_BLACK : SSD1306_WHITE);
      oled.setCursor(24, 10);
      oled.print("ALARM!");
      oled.setTextColor(SSD1306_WHITE);
      uiTextCenter(buf, 64, 34, 3);
      uiTextCenter("sentuh untuk mati", 64, 57, 1);
      oled.display();
    }
    soundUpdate();
    if (inputAnyDown()) break;
    delay(5);
  }
  soundStop();
  while (inputAnyDown()) { delay(10); }
  inputReset();
}
