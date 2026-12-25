#include "app.h"

// Voltage divider 2x100k dari BAT+ ke GPIO0 (ADC1).
// Persen baterai = perkiraan dari tegangan LiPo, bukan pengukuran kapasitas asli.

static float volts = 0;
static int   pct = -1;
static uint32_t lastRead = 0;

#if HAS_BAT_DIVIDER
// tegangan (V) -> persen, diinterpolasi linear antar titik
static const struct { float v; uint8_t p; } CURVE[] = {
  {3.30f, 0}, {3.50f, 5}, {3.65f, 15}, {3.73f, 30}, {3.80f, 45},
  {3.87f, 60}, {3.95f, 75}, {4.05f, 90}, {4.15f, 100}
};

static int voltsToPct(float v) {
  const int n = sizeof(CURVE) / sizeof(CURVE[0]);
  if (v <= CURVE[0].v) return 0;
  if (v >= CURVE[n - 1].v) return 100;
  for (int i = 1; i < n; i++) {
    if (v <= CURVE[i].v) {
      float t = (v - CURVE[i - 1].v) / (CURVE[i].v - CURVE[i - 1].v);
      return (int)(CURVE[i - 1].p + t * (CURVE[i].p - CURVE[i - 1].p) + 0.5f);
    }
  }
  return 100;
}
#endif

void batteryUpdate(bool force) {
#if HAS_BAT_DIVIDER
  uint32_t now = millis();
  if (!force && lastRead != 0 && now - lastRead < 10000) return;
  lastRead = now;

  analogSetPinAttenuation(PIN_BAT_ADC, ADC_11db);
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) { mv += analogReadMilliVolts(PIN_BAT_ADC); delayMicroseconds(300); }
  float v = (mv / 16.0f) * BAT_DIVIDER_RATIO / 1000.0f;

  volts = (volts == 0 || force) ? v : volts * 0.7f + v * 0.3f;   // haluskan
  pct = voltsToPct(volts);
#else
  (void)force;
#endif
}

int   batteryPercent() { return pct; }
float batteryVolts()   { return volts; }
bool  batteryPresent() { return HAS_BAT_DIVIDER && pct >= 0; }
