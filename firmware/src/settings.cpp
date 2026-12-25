#include "app.h"
#include <Preferences.h>

Settings cfg;
static Preferences prefs;

void settingsLoad() {
  prefs.begin("kalaprana", false);
  cfg.alarmH        = prefs.getUChar("ah", 7);
  cfg.alarmM        = prefs.getUChar("am", 0);
  cfg.alarmOn       = prefs.getBool("aon", false);
  cfg.tzMin         = prefs.getShort("tz", 420);
  cfg.lat           = prefs.getFloat("lat", -6.2f);
  cfg.lon           = prefs.getFloat("lon", 106.8f);
  cfg.brightness    = prefs.getUChar("br", 128);
  cfg.screenTimeout = prefs.getUChar("to", 15);
  cfg.sound         = prefs.getBool("snd", true);
  cfg.h24           = prefs.getBool("h24", true);
  cfg.fahrenheit    = prefs.getBool("f", false);
  cfg.highScore     = prefs.getUShort("hs", 0);
  cfg.lastBpm       = prefs.getUChar("bpm", 0);
  cfg.lastBpmEpoch  = prefs.getULong("bpmt", 0);
  cfg.ssid          = prefs.getString("ssid", "");
  cfg.pass          = prefs.getString("pass", "");
}

void settingsSaveAlarm() {
  prefs.putUChar("ah", cfg.alarmH);
  prefs.putUChar("am", cfg.alarmM);
  prefs.putBool("aon", cfg.alarmOn);
}

void settingsSaveMisc() {
  prefs.putShort("tz", cfg.tzMin);
  prefs.putFloat("lat", cfg.lat);
  prefs.putFloat("lon", cfg.lon);
  prefs.putUChar("br", cfg.brightness);
  prefs.putUChar("to", cfg.screenTimeout);
  prefs.putBool("snd", cfg.sound);
  prefs.putBool("h24", cfg.h24);
  prefs.putBool("f", cfg.fahrenheit);
}

void settingsSaveWifi() {
  prefs.putString("ssid", cfg.ssid);
  prefs.putString("pass", cfg.pass);
}

void settingsSaveHigh() { prefs.putUShort("hs", cfg.highScore); }

void settingsSaveBpm() {
  prefs.putUChar("bpm", cfg.lastBpm);
  prefs.putULong("bpmt", cfg.lastBpmEpoch);
}
