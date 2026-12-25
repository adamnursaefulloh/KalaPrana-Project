#include "app.h"

// ---------------- Tombol (debounce, tekan singkat / tahan) ----------------
struct Btn {
  uint8_t  pin;
  uint16_t holdMs;
  bool     raw, stable, longSent;
  uint32_t changedAt, pressedAt;
};
static Btn bL = {PIN_BTN_LEFT,  BTN_LONG_MS, false, false, false, 0, 0};
static Btn bR = {PIN_BTN_RIGHT, BTN_WEB_MS,  false, false, false, 0, 0};

static BtnEv pollBtn(Btn& b) {
  bool r = (digitalRead(b.pin) == LOW);
  uint32_t now = millis();
  if (r != b.raw) { b.raw = r; b.changedAt = now; }
  BtnEv ev = BE_NONE;
  if (now - b.changedAt >= 25 && r != b.stable) {
    b.stable = r;
    if (r) { b.pressedAt = now; b.longSent = false; }
    else if (!b.longSent) ev = BE_SHORT;           // dilepas sebelum waktu tahan
  }
  if (b.stable && !b.longSent && now - b.pressedAt >= b.holdMs) {
    b.longSent = true;
    ev = BE_LONG;
  }
  return ev;
}

// ---------------- Sensor sentuh (tap 1-4x, tahan) ----------------
static bool tRaw = false, tDown = false, tHoldSent = false;
static uint32_t tChanged = 0, tPressAt = 0, tReleaseAt = 0;
static uint8_t tTaps = 0;

static void pollTouch(InputState& s) {
  bool r = (digitalRead(PIN_TOUCH) == TOUCH_ACTIVE_LEVEL);
  uint32_t now = millis();
  if (r != tRaw) { tRaw = r; tChanged = now; }

  if (now - tChanged >= 15 && r != tDown) {
    tDown = r;
    if (tDown) {
      tPressAt = now;
      tHoldSent = false;
      s.touchEdge = true;
    } else if (!tHoldSent) {
      tTaps++;
      tReleaseAt = now;
    }
  }
  if (tDown && !tHoldSent && now - tPressAt >= TOUCH_HOLD_MS) {
    tHoldSent = true;
    tTaps = 0;
    s.touch = TE_HOLD;
  }
  if (!tDown && tTaps > 0 && now - tReleaseAt >= TOUCH_TAP_GAP_MS) {
    uint8_t n = tTaps > 4 ? 4 : tTaps;
    s.touch = (TouchEv)(TE_TAP1 + n - 1);
    tTaps = 0;
  }
  s.touchDown = tDown;
}

void inputInit() {
  pinMode(PIN_BTN_LEFT, INPUT_PULLUP);
  pinMode(PIN_BTN_RIGHT, INPUT_PULLUP);
  pinMode(PIN_TOUCH, INPUT);
}

void inputPoll(InputState& s) {
  s = InputState();
  s.left  = pollBtn(bL);
  s.right = pollBtn(bR);
  pollTouch(s);
  s.activity = s.left || s.right || s.touch || s.touchEdge || bL.stable || bR.stable || tDown;
}

bool inputAnyDown() {
  return digitalRead(PIN_BTN_LEFT) == LOW || digitalRead(PIN_BTN_RIGHT) == LOW ||
         digitalRead(PIN_TOUCH) == TOUCH_ACTIVE_LEVEL;
}

// Lupakan semua status (dipakai setelah fungsi yang memblokir)
void inputReset() {
  bL.raw = bL.stable = bL.longSent = false;
  bR.raw = bR.stable = bR.longSent = false;
  tRaw = tDown = tHoldSent = false;
  tTaps = 0;
}
