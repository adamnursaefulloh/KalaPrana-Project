#include "app.h"

// Buzzer pasif lewat LEDC. Kompatibel Arduino-ESP32 core 2.x dan 3.x.
// Semua suara NON-BLOCKING: nada masuk antrean, soundUpdate() yang memutarnya.

#define LEDC_CH   0
#define LEDC_RES  8

struct Note { uint16_t f; uint16_t ms; };   // f = 0 -> jeda
#define QMAX 12
static Note queue_[QMAX];
static uint8_t qHead = 0, qCount = 0;
static uint32_t noteEnd = 0;
static bool playing = false;

static void hwTone(uint16_t f) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  if (f) ledcWriteTone(PIN_BUZZER, f); else ledcWriteTone(PIN_BUZZER, 0);
#else
  if (f) ledcWriteTone(LEDC_CH, f); else ledcWriteTone(LEDC_CH, 0);
#endif
}

void soundInit() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_BUZZER, 2000, LEDC_RES);
#else
  ledcSetup(LEDC_CH, 2000, LEDC_RES);
  ledcAttachPin(PIN_BUZZER, LEDC_CH);
#endif
  hwTone(0);
}

static void push(uint16_t f, uint16_t ms) {
  if (qCount >= QMAX) return;
  queue_[(qHead + qCount) % QMAX] = {f, ms};
  qCount++;
}

void soundStop() {
  qCount = 0;
  playing = false;
  hwTone(0);
}

void soundTone(uint16_t f, uint16_t ms) {
  if (!cfg.sound) return;
  push(f, ms);
}

void soundUpdate() {
  uint32_t now = millis();
  if (playing && (int32_t)(now - noteEnd) >= 0) {
    playing = false;
    hwTone(0);
  }
  if (!playing && qCount > 0) {
    Note n = queue_[qHead];
    qHead = (qHead + 1) % QMAX;
    qCount--;
    hwTone(n.f);
    noteEnd = now + n.ms;
    playing = true;
  }
}

void soundPlay(Snd s) {
  if (!cfg.sound) return;
  switch (s) {
    case SND_CLICK:    push(2000, 25); break;
    case SND_NAV:      push(1600, 20); break;
    case SND_START:    push(1500, 70); push(0, 30); push(2000, 70); break;
    case SND_DONE:     push(2000, 90); push(0, 40); push(2500, 90); push(0, 40); push(3000, 140); break;
    case SND_FAIL:     push(500, 150); push(0, 50); push(350, 250); break;
    case SND_SAVE:     push(2000, 60); push(0, 30); push(2600, 90); break;
    case SND_JUMP:     push(1200, 35); push(1700, 35); break;
    case SND_OVER:     push(800, 120); push(600, 120); push(400, 260); break;
    case SND_ALARM:    push(2500, 130); push(0, 80); push(2500, 130); push(0, 600); break;
    case SND_BEAT:     push(1400, 14); break;
    case SND_ON:       push(1800, 60); push(2400, 60); break;
    case SND_OFF:      push(2400, 60); push(1800, 60); break;
    case SND_HAPPY:    push(1800, 60); push(2300, 60); push(2800, 120); break;
    case SND_SURPRISE: push(900, 60); push(2600, 140); break;
  }
}
