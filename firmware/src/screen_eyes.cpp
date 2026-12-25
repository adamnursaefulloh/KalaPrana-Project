#include "app.h"
#include <math.h>

// LAYAR 5 - Mata robot
//  sentuh 1x bingung | 2x kaget | 3x marah | 4x jatuh cinta | tahan = senang
//  diam saja: berkedip & melirik acak; 25 detik tanpa sentuhan: ngantuk

static const uint16_t CW = SSD1306_WHITE, CB = SSD1306_BLACK;

enum Mood : uint8_t { M_NORMAL, M_CONFUSED, M_SURPRISED, M_ANGRY, M_LOVE, M_HAPPY, M_SLEEPY };

struct Eye { float w, hl, hr, r, gap, angry, happy, pupil; };

static Mood mood = M_NORMAL;
static Eye cur = {34, 38, 38, 10, 14, 0, 0, 0};
static Eye tgt = cur;
static uint32_t moodStart = 0, moodUntil = 0, lastInteract = 0;
static uint32_t nextBlink = 0, blinkStart = 0, nextGaze = 0, lastStep = 0;
static float gazeX = 0, gazeY = 0, gazeTX = 0, gazeTY = 0;

static void setMood(Mood m, uint32_t durMs) {
  mood = m;
  moodStart = millis();
  moodUntil = durMs ? moodStart + durMs : 0;
  lastInteract = moodStart;
}

static void enter() {
  mood = M_NORMAL;
  moodUntil = 0;
  lastInteract = millis();
  nextBlink = lastInteract + 1800;
  nextGaze = lastInteract + 1200;
  cur = tgt = Eye{34, 38, 38, 10, 14, 0, 0, 0};
}

static void approach(float& v, float t, float k) { v += (t - v) * k; }

static void animate(uint32_t now) {
  switch (mood) {
    case M_NORMAL:    tgt = Eye{34, 38, 38, 10, 14, 0, 0, 0}; break;
    case M_CONFUSED:  tgt = Eye{34, 26, 42, 10, 12, 0, 0, 0}; break;
    case M_SURPRISED: tgt = Eye{40, 46, 46, 20, 10, 0, 0, 5}; break;
    case M_ANGRY:     tgt = Eye{36, 34, 34, 8, 12, 1, 0, 0}; break;
    case M_LOVE:      tgt = Eye{34, 34, 34, 10, 14, 0, 0, 0}; break;
    case M_HAPPY:     tgt = Eye{36, 34, 34, 16, 12, 0, 1, 0}; break;
    case M_SLEEPY:    tgt = Eye{36, 10, 10, 5, 14, 0, 0, 0}; break;
  }
  approach(cur.w, tgt.w, 0.3f);   approach(cur.hl, tgt.hl, 0.3f);
  approach(cur.hr, tgt.hr, 0.3f); approach(cur.r, tgt.r, 0.3f);
  approach(cur.gap, tgt.gap, 0.3f);
  approach(cur.angry, tgt.angry, 0.3f); approach(cur.happy, tgt.happy, 0.3f);
  approach(cur.pupil, tgt.pupil, 0.3f);

  if (mood == M_NORMAL && now >= nextGaze) {          // lirik acak
    gazeTX = (float)random(-12, 13);
    gazeTY = (float)random(-6, 7);
    nextGaze = now + random(1200, 3500);
  }
  if (mood != M_NORMAL) { gazeTX = 0; gazeTY = 0; }
  approach(gazeX, gazeTX, 0.25f);
  approach(gazeY, gazeTY, 0.25f);

  if (now >= nextBlink) {                              // kedip acak
    blinkStart = now;
    nextBlink = now + random(2200, 5500);
  }
}

static void update(uint32_t now, const InputState& in) {
  if (in.touchEdge && mood == M_SLEEPY) setMood(M_NORMAL, 0);
  if (in.touch != TE_NONE || in.touchEdge) lastInteract = now;

  switch (in.touch) {
    case TE_TAP1: setMood(M_CONFUSED, 2400); soundPlay(SND_CLICK); break;
    case TE_TAP2: setMood(M_SURPRISED, 1800); soundPlay(SND_SURPRISE); break;
    case TE_TAP3: setMood(M_ANGRY, 2400); soundTone(300, 120); break;
    case TE_TAP4: setMood(M_LOVE, 3200); soundPlay(SND_SAVE); break;
    case TE_HOLD: setMood(M_HAPPY, 2800); soundPlay(SND_HAPPY); break;
    default: break;
  }

  if (moodUntil && now > moodUntil) { mood = M_NORMAL; moodUntil = 0; }
  if (mood == M_NORMAL && now - lastInteract > 25000UL) mood = M_SLEEPY;

  if (now - lastStep >= 33) {
    lastStep = now;
    animate(now);
  }
}

static void drawEyes() {
  uint32_t now = millis();

  // kedip: tutup cepat, buka agak lambat
  float bf = 1.0f;
  uint32_t bt = now - blinkStart;
  if (bt < 170 && mood != M_LOVE && mood != M_SLEEPY) {
    bf = bt < 70 ? 1.0f - 0.9f * (bt / 70.0f) : 0.1f + 0.9f * ((bt - 70) / 100.0f);
  }

  float jit = 0;
  if (mood == M_CONFUSED && now - moodStart < 1500) jit = sinf((now - moodStart) * 0.03f) * 5.0f;
  if (mood == M_ANGRY) jit = sinf(now * 0.09f) * 1.3f;

  float w = cur.w, gap = cur.gap;
  float hL = cur.hl * bf, hR = cur.hr * bf;
  float xl = (128.0f - (2 * w + gap)) / 2.0f + gazeX + jit;
  float xr = xl + w + gap;
  float yl = 32.0f - hL / 2.0f + gazeY;
  float yr = 32.0f - hR / 2.0f + gazeY;
  int r = (int)cur.r;

  if (mood == M_LOVE) {                                // mata hati yang berdenyut
    float p = 1.0f + 0.18f * sinf(now * 0.012f);
    int hr_ = (int)(8 * p);
    uiHeart(40, 28, hr_, true);
    uiHeart(88, 28, hr_, true);
    return;
  }

  oled.fillRoundRect((int)xl, (int)yl, (int)w, (int)hL, r, CW);
  oled.fillRoundRect((int)xr, (int)yr, (int)w, (int)hR, r, CW);

  if (cur.pupil > 0.5f) {                              // kaget: bola mata kecil
    oled.fillCircle((int)(xl + w / 2 + gazeX * 0.2f), (int)(yl + hL / 2), (int)cur.pupil, CB);
    oled.fillCircle((int)(xr + w / 2 + gazeX * 0.2f), (int)(yr + hR / 2), (int)cur.pupil, CB);
  }
  if (cur.angry > 0.05f) {                             // kelopak miring ke tengah
    int a = (int)(cur.angry * hL * 0.55f);
    oled.fillTriangle((int)xl - 1, (int)yl - 1, (int)(xl + w) + 1, (int)yl - 1, (int)(xl + w) + 1, (int)yl + a, CB);
    oled.fillTriangle((int)xr - 1, (int)yr - 1, (int)(xr + w) + 1, (int)yr - 1, (int)xr - 1, (int)yr + a, CB);
  }
  if (cur.happy > 0.05f) {                             // kelopak bawah naik: mata tersenyum
    int cut = (int)(cur.happy * hL * 0.55f);
    oled.fillRoundRect((int)xl - 1, (int)(yl + hL) - cut, (int)w + 2, (int)hL, r, CB);
    oled.fillRoundRect((int)xr - 1, (int)(yr + hR) - cut, (int)w + 2, (int)hR, r, CB);
  }
}

static void draw() {
  oled.clearDisplay();
  drawEyes();
  oled.setTextColor(CW);

  uint32_t now = millis();
  if (mood == M_CONFUSED) {
    oled.setTextSize(2);
    oled.setCursor(112, 0);
    oled.print("?");
  } else if (mood == M_SURPRISED) {
    oled.setTextSize(2);
    oled.setCursor(114, 0);
    oled.print("!");
  } else if (mood == M_SLEEPY) {
    int ph = (now / 600) % 3;
    oled.setTextSize(1);
    oled.setCursor(96, 8);  oled.print("z");
    if (ph >= 1) { oled.setTextSize(1); oled.setCursor(104, 3); oled.print("z"); }
    if (ph >= 2) { oled.setTextSize(2); oled.setCursor(112, 0); oled.print("Z"); }
  }
}

static bool busy() { return false; }

const Screen screenEyes = {"MATA ROBOT", enter, update, draw, 33, busy};
