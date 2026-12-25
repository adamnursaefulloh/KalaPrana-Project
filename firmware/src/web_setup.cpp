#include "app.h"
#include <WiFi.h>
#include <WebServer.h>
#include "webpage.h"

// Web setup: jam membuat WiFi "Kalaprana", HP membuka http://192.168.4.1
// Semua endpoint membalas JSON {"ok":1,"msg":"..."} kecuali /status.

static WebServer server(80);
static bool routesReady = false;

static String jsonEsc(const String& s) {
  String o;
  o.reserve(s.length() + 4);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}

static void reply(bool ok, const String& msg) {
  String j = String("{\"ok\":") + (ok ? 1 : 0) + ",\"msg\":\"" + jsonEsc(msg) + "\"}";
  server.send(ok ? 200 : 400, "application/json", j);
}

static void hRoot() { server.send_P(200, "text/html", PAGE); }

static void hStatus() {
  batteryUpdate(true);
  struct tm t;
  timeNow(t);
  long wage = weather.valid ? (long)(timeEpoch() - weather.fetched) : -1;

  String j;
  j.reserve(520);
  j += "{\"valid\":";   j += timeValid() ? 1 : 0;
  j += ",\"epoch\":";   j += (unsigned long)timeEpoch();
  j += ",\"h\":";       j += t.tm_hour;
  j += ",\"m\":";       j += t.tm_min;
  j += ",\"s\":";       j += t.tm_sec;
  j += ",\"tz\":";      j += cfg.tzMin;
  j += ",\"ah\":";      j += cfg.alarmH;
  j += ",\"am\":";      j += cfg.alarmM;
  j += ",\"aon\":";     j += cfg.alarmOn ? 1 : 0;
  j += ",\"ssid\":\"";  j += jsonEsc(cfg.ssid); j += "\"";
  j += ",\"bat\":";     j += batteryPercent();
  j += ",\"bv\":";      j += String(batteryVolts(), 2);
  j += ",\"bpm\":";     j += cfg.lastBpm;
  j += ",\"wt\":";      j += String(weather.temp, 1);
  j += ",\"wc\":";      j += weather.code;
  j += ",\"wage\":";    j += wage;
  j += ",\"lat\":";     j += String(cfg.lat, 4);
  j += ",\"lon\":";     j += String(cfg.lon, 4);
  j += ",\"br\":";      j += cfg.brightness;
  j += ",\"to\":";      j += cfg.screenTimeout;
  j += ",\"snd\":";     j += cfg.sound ? 1 : 0;
  j += ",\"h24\":";     j += cfg.h24 ? 1 : 0;
  j += ",\"f\":";       j += cfg.fahrenheit ? 1 : 0;
  j += ",\"hs\":";      j += cfg.highScore;
  j += ",\"fw\":\"";    j += FW_VERSION; j += "\"}";
  server.send(200, "application/json", j);
}

static void hSet() {
  if (!server.hasArg("ms")) return reply(false, "Waktu kosong");
  int64_t ms = strtoll(server.arg("ms").c_str(), nullptr, 10);
  if (ms < 1700000000000LL) return reply(false, "Waktu HP tidak valid");

  if (server.hasArg("tz")) {
    int tz = server.arg("tz").toInt();
    if (tz >= -720 && tz <= 840 && tz != cfg.tzMin) {
      cfg.tzMin = tz;
      timeApplyTz();
      settingsSaveMisc();
    }
  }
  timeSetEpochMs(ms);

  struct tm t;
  timeNow(t);
  char b[40];
  snprintf(b, sizeof(b), "Jam diatur %02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  soundPlay(SND_SAVE);
  reply(true, b);
}

static void hAlarm() {
  if (!server.hasArg("h") || !server.hasArg("m")) return reply(false, "Data alarm kurang");
  int h = server.arg("h").toInt(), m = server.arg("m").toInt();
  if (h < 0 || h > 23 || m < 0 || m > 59) return reply(false, "Jam alarm tidak valid");
  cfg.alarmH = h; cfg.alarmM = m;
  cfg.alarmOn = server.arg("on") == "1";
  settingsSaveAlarm();
  soundPlay(SND_SAVE);
  char b[40];
  if (cfg.alarmOn) snprintf(b, sizeof(b), "Alarm aktif %02d:%02d", h, m);
  else snprintf(b, sizeof(b), "Alarm dimatikan");
  reply(true, b);
}

static void hWifi() {
  cfg.ssid = server.arg("ssid");
  cfg.pass = server.arg("pass");
  settingsSaveWifi();
  soundPlay(SND_SAVE);
  reply(true, cfg.ssid.length() ? "WiFi tersimpan" : "WiFi dihapus");
}

static void hCfg() {
  if (server.hasArg("tz")) {
    int v = server.arg("tz").toInt();
    if (v < -720 || v > 840) return reply(false, "Zona waktu tidak valid");
    cfg.tzMin = v;
  }
  if (server.hasArg("lat")) {
    float v = server.arg("lat").toFloat();
    if (v < -90 || v > 90) return reply(false, "Lintang harus -90..90");
    cfg.lat = v;
  }
  if (server.hasArg("lon")) {
    float v = server.arg("lon").toFloat();
    if (v < -180 || v > 180) return reply(false, "Bujur harus -180..180");
    cfg.lon = v;
  }
  if (server.hasArg("br")) cfg.brightness = constrain(server.arg("br").toInt(), 1, 255);
  if (server.hasArg("to")) cfg.screenTimeout = constrain(server.arg("to").toInt(), 5, 120);
  if (server.hasArg("snd")) cfg.sound = server.arg("snd") == "1";
  if (server.hasArg("h24")) cfg.h24 = server.arg("h24") == "1";
  if (server.hasArg("f"))   cfg.fahrenheit = server.arg("f") == "1";

  timeApplyTz();
  oledSetBrightness(cfg.brightness);
  settingsSaveMisc();
  soundPlay(SND_SAVE);
  reply(true, "Pengaturan tersimpan");
}

static void hAct() {
  String a = server.arg("do");
  if (a == "beep")          { soundPlay(SND_DONE); reply(true, "Bip"); }
  else if (a == "reseths")  { cfg.highScore = 0; settingsSaveHigh(); reply(true, "Skor game direset"); }
  else if (a == "clearbpm") { cfg.lastBpm = 0; cfg.lastBpmEpoch = 0; settingsSaveBpm(); reply(true, "Riwayat BPM dihapus"); }
  else if (a == "reboot")   { reply(true, "Jam restart..."); delay(400); ESP.restart(); }
  else reply(false, "Perintah tidak dikenal");
}

static void drawInfo(uint32_t leftMs) {
  char b[32];
  oled.clearDisplay();
  oled.fillRect(0, 0, 128, 10, SSD1306_WHITE);
  oled.setTextColor(SSD1306_BLACK);
  oled.setTextSize(1);
  oled.setCursor(30, 1);
  oled.print("WEB SETUP");
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 14); oled.print("WiFi: " AP_SSID);
  oled.setCursor(0, 24); oled.print("Pass: " AP_PASS);
  oled.setCursor(0, 34); oled.print("Buka: 192.168.4.1");
  snprintf(b, sizeof(b), "HP: %d   sisa %d:%02d", WiFi.softAPgetStationNum(),
           (int)(leftMs / 60000), (int)((leftMs / 1000) % 60));
  oled.setCursor(0, 46); oled.print(b);
  oled.setCursor(0, 56); oled.print("tekan tombol = keluar");
  oled.display();
}

void webSetupRun() {
WiFi.mode(WIFI_AP);
WiFi.setTxPower(WIFI_POWER_8_5dBm);
WiFi.softAP(AP_SSID, AP_PASS, 6);
  delay(150);

  if (!routesReady) {
    server.on("/", hRoot);
    server.on("/status", hStatus);
    server.on("/set", hSet);
    server.on("/alarm", hAlarm);
    server.on("/wifi", hWifi);
    server.on("/cfg", hCfg);
    server.on("/act", hAct);
    server.onNotFound([]() { server.send(404, "text/plain", "Tidak ada"); });
    routesReady = true;
  }
  server.begin();
  soundPlay(SND_ON);

  uint32_t t0 = millis(), lastDraw = 0;
  bool exitNow = false;
  while (!exitNow && millis() - t0 < WEB_TIMEOUT_MS) {
    server.handleClient();
    soundUpdate();

    InputState in;
    inputPoll(in);
    if (in.left == BE_SHORT || in.right == BE_SHORT || in.touch != TE_NONE) exitNow = true;

    if (millis() - lastDraw >= 1000) {
      lastDraw = millis();
      drawInfo(WEB_TIMEOUT_MS - (millis() - t0));
    }
    alarmCheck();
    delay(2);
  }

  server.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_OFF);
  soundPlay(SND_OFF);
  inputReset();
}
