#pragma once
// Deklarasi bersama semua modul Kalaprana.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>
#include "config.h"

extern Adafruit_SSD1306 oled;
void oledSetBrightness(uint8_t v);
void oledPower(bool on);

// ======================= Pengaturan (tersimpan di flash) =======================
struct Settings {
  uint8_t  alarmH = 7, alarmM = 0;
  bool     alarmOn = false;
  int16_t  tzMin = 420;            // menit dari UTC, 420 = WIB (UTC+7)
  float    lat = -6.2f, lon = 106.8f;  // default Jakarta
  uint8_t  brightness = 128;       // kontras OLED 0..255
  uint8_t  screenTimeout = 15;     // detik sebelum layar mati
  bool     sound = true;
  bool     h24 = true;             // format jam di layar 1
  bool     fahrenheit = false;
  uint16_t highScore = 0;
  uint8_t  lastBpm = 0;
  uint32_t lastBpmEpoch = 0;
  String   ssid, pass;
};
extern Settings cfg;
void settingsLoad();
void settingsSaveAlarm();
void settingsSaveMisc();
void settingsSaveWifi();
void settingsSaveHigh();
void settingsSaveBpm();

// ============================== Waktu ==============================
void   timeInit();
void   timeApplyTz();                 // pasang zona waktu dari cfg.tzMin
const char* timeTzString();           // string TZ POSIX, mis. "UTC-7"
bool   timeValid();                   // sudah pernah disinkron?
void   timeNow(struct tm& t);
time_t timeEpoch();
void   timeSetEpochMs(int64_t ms);
const char* dayShort(int wday);       // MIN SEN SEL ...
const char* dayLong(int wday);        // MINGGU SENIN ...
const char* monthShort(int mon);      // JAN FEB ... DES

// ============================== Suara ==============================
enum Snd : uint8_t {
  SND_CLICK, SND_NAV, SND_START, SND_DONE, SND_FAIL, SND_SAVE,
  SND_JUMP, SND_OVER, SND_ALARM, SND_BEAT, SND_ON, SND_OFF, SND_HAPPY, SND_SURPRISE
};
void soundInit();
void soundPlay(Snd s);
void soundTone(uint16_t freq, uint16_t ms);
void soundStop();
void soundUpdate();                   // panggil tiap loop

// ============================== Input ==============================
enum BtnEv : uint8_t { BE_NONE, BE_SHORT, BE_LONG };
enum TouchEv : uint8_t { TE_NONE, TE_TAP1, TE_TAP2, TE_TAP3, TE_TAP4, TE_HOLD };
struct InputState {
  BtnEv   left = BE_NONE;             // pin 3
  BtnEv   right = BE_NONE;            // pin 10 (BE_LONG = web setup)
  TouchEv touch = TE_NONE;
  bool    touchDown = false;          // sedang disentuh
  bool    touchEdge = false;          // baru mulai disentuh (untuk game)
  bool    activity = false;           // ada input apa pun
};
void inputInit();
void inputPoll(InputState& s);
bool inputAnyDown();
void inputReset();

// ============================== Baterai ==============================
void  batteryUpdate(bool force = false);
int   batteryPercent();               // 0..100, -1 kalau tidak ada divider
float batteryVolts();
bool  batteryPresent();

// ============================== Cuaca & NTP ==============================
struct WeatherData {
  bool    valid = false;
  float   temp = 0;                   // Celsius
  uint8_t code = 0;                   // kode WMO
  uint8_t hum = 0;
  float   wind = 0;                   // km/jam
  time_t  fetched = 0;
};
extern WeatherData weather;
enum WeatherIcon : uint8_t { WI_SUN, WI_PARTLY, WI_CLOUD, WI_FOG, WI_RAIN, WI_STORM, WI_SNOW };
bool        netRefresh(bool doWeather, const char** err);   // WiFi -> NTP -> cuaca -> WiFi mati
const char* weatherText(uint8_t code);
WeatherIcon weatherIcon(uint8_t code);
float       tempShown(float celsius);                        // sesuai cfg.fahrenheit

// ============================== Detak jantung ==============================
enum HrState : uint8_t { HR_IDLE, HR_MEASURING, HR_RESULT, HR_FAIL };
#define HR_WAVE_N 64
struct HrData {
  HrState state = HR_IDLE;
  uint8_t live = 0;                   // BPM sementara
  uint8_t result = 0;                 // BPM akhir
  uint8_t beats = 0;
  bool    contact = false;
  uint32_t startMs = 0;
  uint32_t beatAt = 0;                // millis() saat denyut terakhir (untuk animasi)
  int8_t  wave[HR_WAVE_N] = {0};      // -20..20
  uint8_t waveHead = 0;
  uint8_t histBpm[5] = {0};
  uint32_t histEpoch[5] = {0};
  uint8_t histCount = 0;
  const char* failMsg = "";
};
extern HrData hr;
bool hrInit();
bool hrAvailable();
void hrStart();
void hrCancel();
void hrUpdate();                      // panggil tiap loop

// ============================== Alarm ==============================
bool alarmCheck();                    // true kalau baru saja berbunyi
void alarmRing();

// ============================== Web setup ==============================
void webSetupRun();

// ============================== UI ==============================
int  uiTextW(const char* s, uint8_t size = 1);
void uiTextCenter(const char* s, int cx, int y, uint8_t size = 1);
void uiTextRight(const char* s, int xr, int y, uint8_t size = 1);
void uiBattery(int x, int y, int pct, bool present);
void uiHeart(int cx, int cy, int r, bool fill);
void uiDegree(int x, int y);
void uiWeatherIcon(int x, int y, WeatherIcon ic);
void uiProgress(int x, int y, int w, int h, float frac);
void uiToast(const char* msg, uint16_t ms = 900);
bool uiToastActive();
void uiToastDraw();

// ============================== Layar ==============================
struct Screen {
  const char* name;
  void (*enter)();
  void (*update)(uint32_t now, const InputState& in);
  void (*draw)();
  uint16_t frameMs;                   // jeda antar gambar ulang
  bool (*busy)();                     // true = jangan matikan layar
};
extern const Screen screenHome, screenHeart, screenAnalog, screenWeather, screenEyes, screenGame;
