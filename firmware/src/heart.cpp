#include "app.h"
#include "MAX30105.h"
#include "heartRate.h"

// Pengukuran BPM NON-BLOCKING: hrUpdate() dipanggil tiap loop, sampel dibaca
// dari FIFO sensor, jadi layar tetap bisa beranimasi selama menunggu.
//
// Sensor disetel 400 sps dengan rata-rata 4 -> keluaran 100 Hz, sesuai yang
// diharapkan checkForBeat() dari library SparkFun. ledMode 2 = LED Merah + IR
// (getFIFOIR butuh mode 2 atau 3).

HrData hr;
static MAX30105 sensor;
static bool sensorOk = false;

static float dc = 0, env = 20, sm = 0;
static uint32_t lastBeat = 0, lastContact = 0, warmupUntil = 0;
static uint8_t sampleCnt = 0;
static float rates[6];
static uint8_t rateN = 0, rateIdx = 0;

bool hrInit() {
  sensorOk = sensor.begin(Wire, I2C_SPEED_FAST);
  if (sensorOk) sensor.shutDown();
  return sensorOk;
}

bool hrAvailable() { return sensorOk; }

static float medianOf(const float* a, uint8_t n, float* mn, float* mx) {
  float t[6];
  for (uint8_t i = 0; i < n; i++) t[i] = a[i];
  for (uint8_t i = 1; i < n; i++) {                 // urut sederhana
    float k = t[i]; int j = i - 1;
    while (j >= 0 && t[j] > k) { t[j + 1] = t[j]; j--; }
    t[j + 1] = k;
  }
  if (mn) *mn = t[0];
  if (mx) *mx = t[n - 1];
  return (n & 1) ? t[n / 2] : (t[n / 2 - 1] + t[n / 2]) * 0.5f;
}

static void fail(const char* msg) {
  sensor.shutDown();
  hr.state = HR_FAIL;
  hr.failMsg = msg;
  soundPlay(SND_FAIL);
}

static void finish() {
  sensor.shutDown();
  float v = medianOf(rates, rateN, nullptr, nullptr);
  hr.result = (uint8_t)(v + 0.5f);
  hr.state = HR_RESULT;

  for (int i = 4; i > 0; i--) { hr.histBpm[i] = hr.histBpm[i - 1]; hr.histEpoch[i] = hr.histEpoch[i - 1]; }
  hr.histBpm[0] = hr.result;
  hr.histEpoch[0] = (uint32_t)timeEpoch();
  if (hr.histCount < 5) hr.histCount++;

  cfg.lastBpm = hr.result;
  cfg.lastBpmEpoch = (uint32_t)timeEpoch();
  settingsSaveBpm();
  soundPlay(SND_DONE);
}

void hrStart() {
  if (!sensorOk) { hr.state = HR_FAIL; hr.failMsg = "Sensor tidak ada"; return; }
  sensor.wakeUp();
  sensor.setup(HR_LED_BRIGHTNESS, 4, 2, 400, 411, 4096);
  sensor.clearFIFO();

  dc = 0; env = 20; sm = 0; sampleCnt = 0;
  rateN = 0; rateIdx = 0; lastBeat = 0;
  hr.state = HR_MEASURING;
  hr.live = 0; hr.result = 0; hr.beats = 0; hr.contact = false; hr.beatAt = 0;
  hr.startMs = millis();
  lastContact = hr.startMs;
  warmupUntil = hr.startMs + 1500;                  // abaikan transien awal
  memset(hr.wave, 0, sizeof(hr.wave));
  hr.waveHead = 0;
}

void hrCancel() {
  if (hr.state == HR_MEASURING) sensor.shutDown();
  hr.state = HR_IDLE;
}

static void processSample(uint32_t ir, uint32_t now) {
  hr.contact = ir > HR_IR_THRESHOLD;
  if (hr.contact) lastContact = now;

  // gelombang untuk layar: buang DC, haluskan, normalkan, balik (puncak = denyut)
  dc = (dc == 0) ? (float)ir : dc * 0.97f + ir * 0.03f;
  sm = sm * 0.6f + ((float)ir - dc) * 0.4f;
  float a = fabsf(sm);
  env = a > env ? a : env * 0.998f;
  if (env < 20) env = 20;
  if (++sampleCnt >= 4) {                            // 100 Hz -> 25 titik/detik
    sampleCnt = 0;
    int v = hr.contact ? (int)(-sm / env * 20.0f) : 0;
    hr.wave[hr.waveHead] = (int8_t)constrain(v, -20, 20);
    hr.waveHead = (hr.waveHead + 1) % HR_WAVE_N;
  }

  if (!hr.contact || now < warmupUntil) return;
  if (!checkForBeat((long)ir)) return;

  uint32_t delta = now - lastBeat;
  lastBeat = now;
  hr.beatAt = now;
  soundPlay(SND_BEAT);
  if (delta < 333 || delta > 1500) return;           // di luar 40..180 BPM

  rates[rateIdx] = 60000.0f / delta;
  rateIdx = (rateIdx + 1) % 6;
  if (rateN < 6) rateN++;
  hr.beats++;
  hr.live = (uint8_t)(medianOf(rates, rateN, nullptr, nullptr) + 0.5f);

  if (rateN >= 6) {                                  // sudah stabil?
    float mn, mx;
    medianOf(rates, rateN, &mn, &mx);
    if (mx - mn <= 8.0f) finish();
  }
}

void hrUpdate() {
  if (hr.state != HR_MEASURING) return;
  uint32_t now = millis();

  sensor.check();
  while (sensor.available()) {
    uint32_t ir = sensor.getFIFOIR();
    sensor.nextSample();
    processSample(ir, now);
    if (hr.state != HR_MEASURING) return;
  }

  if (now - lastContact > HR_NO_CONTACT_MS) { fail("Tempel sensor"); return; }
  if (now - hr.startMs > HR_TIMEOUT_MS) {
    if (rateN >= 3) finish();
    else fail("Sinyal lemah");
  }
}
