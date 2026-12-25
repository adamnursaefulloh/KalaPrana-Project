#include "app.h"
#include <math.h>

// LAYAR 6 - Dino Run
//  sentuh = lompat (tahan = lompat lebih tinggi). Saat game over, sentuh = main lagi.

static const uint16_t CW = SSD1306_WHITE, CB = SSD1306_BLACK;

#define GROUND_Y   56        // garis tanah
#define DINO_X     14
#define DINO_W     14
#define DINO_H     16
#define GRAVITY    0.9f
#define JUMP_V     -7.6f
#define STEP_MS    33
#define MAX_OBS    3

enum GState : uint8_t { G_READY, G_PLAY, G_OVER };
struct Obs { float x; uint8_t w, h; bool on; };

static GState state = G_READY;
static float dinoY = 0, vy = 0;          // dinoY = tinggi dari tanah (px)
static float speed = 3.0f, dist = 0, groundOff = 0, cloudOff = 0;
static Obs obs[MAX_OBS];
static float nextGap = 0;
static bool jumpQueued = false, held = false, newRecord = false;
static uint32_t lastStep = 0, overAt = 0;
static uint8_t frameNo = 0;

static int score() { return (int)(dist / 9.0f); }

static void resetGame() {
  state = G_PLAY;
  dinoY = 0; vy = 0; speed = 3.0f; dist = 0; frameNo = 0;
  nextGap = 70;
  newRecord = false;
  for (auto& o : obs) o.on = false;
  jumpQueued = false;
}

static void enter() {
  state = G_READY;
  dinoY = 0; vy = 0;
  for (auto& o : obs) o.on = false;
}

static void spawn() {
  for (auto& o : obs) {
    if (o.on) continue;
    int t = random(0, 10);
    if (t < 6)      { o.w = 7;  o.h = (uint8_t)random(11, 19); }   // kaktus tunggal
    else if (t < 9) { o.w = 15; o.h = (uint8_t)random(11, 15); }   // kaktus ganda
    else            { o.w = 21; o.h = 12; }                        // kaktus triple
    o.x = 128;
    o.on = true;
    nextGap = 55 + speed * 12 + random(0, 60);
    return;
  }
}

static bool hit() {
  float dx0 = DINO_X + 2, dx1 = DINO_X + DINO_W - 2;
  float dy0 = GROUND_Y - dinoY - DINO_H + 2, dy1 = GROUND_Y - dinoY;
  for (auto& o : obs) {
    if (!o.on) continue;
    float ox0 = o.x + 1, ox1 = o.x + o.w - 1, oy0 = GROUND_Y - o.h;
    if (dx1 > ox0 && dx0 < ox1 && dy1 > oy0 && dy0 < GROUND_Y) return true;
  }
  return false;
}

static void gameOver() {
  state = G_OVER;
  overAt = millis();
  soundPlay(SND_OVER);
  int s = score();
  if (s > cfg.highScore) {
    cfg.highScore = s;
    settingsSaveHigh();
    newRecord = true;
  }
}

static void step() {
  frameNo++;
  speed = 3.0f + dist * 0.00045f;
  if (speed > 7.5f) speed = 7.5f;
  dist += speed;
  groundOff += speed;
  cloudOff += speed * 0.25f;

  if (jumpQueued) {
    if (dinoY <= 0.01f) { vy = JUMP_V; soundPlay(SND_JUMP); }
    jumpQueued = false;
  }
  if (!held && vy < -5.0f) vy = -5.0f;           // lepas cepat = lompatan pendek
  if (dinoY > 0 || vy < 0) {
    vy += GRAVITY;
    dinoY -= vy;
    if (dinoY <= 0) { dinoY = 0; vy = 0; }
  }

  for (auto& o : obs) {
    if (!o.on) continue;
    o.x -= speed;
    if (o.x + o.w < 0) o.on = false;
  }
  nextGap -= speed;
  if (nextGap <= 0) spawn();

  if (hit()) gameOver();
}

static void update(uint32_t now, const InputState& in) {
  held = in.touchDown;
  if (in.touchEdge) {
    if (state == G_READY) { resetGame(); jumpQueued = true; }
    else if (state == G_OVER && now - overAt > 600) resetGame();
    else if (state == G_PLAY) jumpQueued = true;
  }
  if (state == G_PLAY && now - lastStep >= STEP_MS) {
    lastStep = now;
    step();
  }
}

// ---------------- gambar ----------------
static void drawDino(int x, int yTop, bool alive) {
  oled.fillRect(x + 6, yTop, 8, 6, CW);                 // kepala
  oled.drawPixel(x + 11, yTop + 1, alive ? CB : CW);    // mata
  if (!alive) { oled.drawPixel(x + 12, yTop + 2, CB); oled.drawPixel(x + 10, yTop + 2, CB); }
  oled.fillRect(x + 3, yTop + 6, 8, 6, CW);             // badan
  oled.fillRect(x, yTop + 7, 3, 2, CW);                 // ekor
  oled.fillRect(x + 11, yTop + 9, 2, 1, CW);            // lengan
  bool air = dinoY > 0.5f;
  int l1 = 4, l2 = 4;
  if (!air && state == G_PLAY) { if ((frameNo / 3) % 2) l1 = 2; else l2 = 2; }
  oled.fillRect(x + 4, yTop + 12, 2, l1, CW);           // kaki
  oled.fillRect(x + 8, yTop + 12, 2, l2, CW);
}

static void drawCactus(const Obs& o) {
  int x = (int)o.x, top = GROUND_Y - o.h;
  int n = o.w >= 21 ? 3 : (o.w >= 15 ? 2 : 1);
  int each = o.w / n;
  for (int i = 0; i < n; i++) {
    int cx = x + i * each + each / 2;
    int h = o.h - (i == 1 ? 3 : 0);
    int t = GROUND_Y - h;
    oled.fillRect(cx - 1, t, 3, h, CW);                 // batang
    oled.fillRect(cx - 3, t + 3, 2, 1, CW);             // lengan kiri
    oled.fillRect(cx - 3, t + 1, 1, 3, CW);
    oled.fillRect(cx + 2, t + 4, 2, 1, CW);             // lengan kanan
    oled.fillRect(cx + 3, t + 2, 1, 3, CW);
  }
  (void)top;
}

static void drawCloud(int x, int y) {
  oled.drawFastHLine(x + 2, y + 3, 10, CW);
  oled.drawFastHLine(x + 4, y + 1, 5, CW);
  oled.drawPixel(x + 1, y + 2, CW);
  oled.drawPixel(x + 12, y + 2, CW);
}

static void draw() {
  oled.clearDisplay();
  oled.setTextColor(CW);
  oled.setTextSize(1);

  // awan & tanah bergulir
  int c1 = 128 - ((int)cloudOff % 200);
  int c2 = 190 - ((int)cloudOff % 260);
  drawCloud(c1, 14);
  drawCloud(c2, 24);
  oled.drawFastHLine(0, GROUND_Y + 1, 128, CW);
  for (int i = 0; i < 128; i += 9) {
    int x = ((i * 7 - (int)groundOff) % 128 + 128) % 128;
    oled.drawPixel(x, GROUND_Y + 3 + (i % 3), CW);
    oled.drawFastHLine((x + 17) % 128, GROUND_Y + 5, 2, CW);
  }

  for (auto& o : obs) if (o.on) drawCactus(o);
  drawDino(DINO_X, GROUND_Y - DINO_H - (int)dinoY, state != G_OVER);

  // skor
  char b[24];
  snprintf(b, sizeof(b), "%05d", score());
  uiTextRight(b, 127, 0);
  snprintf(b, sizeof(b), "HI %05d", cfg.highScore);
  oled.setCursor(0, 0);
  oled.print(b);

  if (state == G_READY) {
    uiTextCenter("DINO RUN", 64, 14, 2);
    uiTextCenter("sentuh untuk main", 64, 34, 1);
  } else if (state == G_OVER) {
    uiTextCenter("GAME OVER", 64, 12, 2);
    if (newRecord && (millis() / 400) % 2) uiTextCenter("REKOR BARU!", 64, 32, 1);
    else { snprintf(b, sizeof(b), "skor %d", score()); uiTextCenter(b, 64, 32, 1); }
    if ((millis() / 500) % 2) uiTextCenter("sentuh: main lagi", 64, 42, 1);
  }
}

static bool busy() { return state == G_PLAY; }

const Screen screenGame = {"GAME DINO", enter, update, draw, 33, busy};
