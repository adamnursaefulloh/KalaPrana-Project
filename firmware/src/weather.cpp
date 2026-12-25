#include "app.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "esp_sntp.h"

WeatherData weather;

// ---------------- teks & ikon dari kode cuaca WMO (Open-Meteo) ----------------
const char* weatherText(uint8_t c) {
  switch (c) {
    case 0:  return "Cerah";
    case 1:  return "Dominan cerah";
    case 2:  return "Berawan sebagian";
    case 3:  return "Mendung";
    case 45: case 48: return "Berkabut";
    case 51: case 53: case 55: case 56: case 57: return "Gerimis";
    case 61: case 63: return "Hujan";
    case 65: case 66: case 67: return "Hujan lebat";
    case 71: case 73: case 75: case 77: return "Salju";
    case 80: case 81: return "Hujan sesaat";
    case 82: return "Hujan deras";
    case 85: case 86: return "Salju sesaat";
    case 95: return "Badai petir";
    case 96: case 99: return "Badai & es";
    default: return "Tak diketahui";
  }
}

WeatherIcon weatherIcon(uint8_t c) {
  if (c == 0 || c == 1) return WI_SUN;
  if (c == 2) return WI_PARTLY;
  if (c == 3) return WI_CLOUD;
  if (c == 45 || c == 48) return WI_FOG;
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82)) return WI_RAIN;
  if ((c >= 71 && c <= 77) || c == 85 || c == 86) return WI_SNOW;
  if (c >= 95) return WI_STORM;
  return WI_CLOUD;
}

float tempShown(float c) { return cfg.fahrenheit ? c * 9.0f / 5.0f + 32.0f : c; }

// ---------------- WiFi / NTP / cuaca ----------------
static bool wifiConnect(uint32_t timeoutMs) {
  WiFi.mode(WIFI_STA);
  WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < timeoutMs) delay(150);
  return WiFi.status() == WL_CONNECTED;
}

static void wifiOff() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

static bool ntpSync(uint32_t timeoutMs) {
  sntp_set_sync_status(SNTP_SYNC_STATUS_RESET);
  configTzTime(timeTzString(), "pool.ntp.org", "time.google.com");
  uint32_t t0 = millis();
  while (millis() - t0 < timeoutMs) {
    if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) {
      sntp_stop();
      return true;
    }
    delay(100);
  }
  sntp_stop();
  return false;
}

static bool fetchWeather(const char** err) {
  char url[230];
  snprintf(url, sizeof(url),
           "http://api.open-meteo.com/v1/forecast?latitude=%.3f&longitude=%.3f"
           "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m",
           cfg.lat, cfg.lon);
  HTTPClient http;
  http.setTimeout(8000);
  if (!http.begin(url)) { *err = "URL cuaca gagal"; return false; }
  int code = http.GET();
  if (code != 200) { http.end(); *err = "Server cuaca error"; return false; }
  String body = http.getString();     // getString() menangani chunked
  http.end();

  JsonDocument doc;
  if (deserializeJson(doc, body)) { *err = "Data cuaca rusak"; return false; }
  JsonObject c = doc["current"];
  if (c.isNull()) { *err = "Data cuaca kosong"; return false; }

  weather.temp  = c["temperature_2m"] | 0.0f;
  weather.hum   = (uint8_t)(c["relative_humidity_2m"] | 0);
  weather.code  = (uint8_t)(c["weather_code"] | 0);
  weather.wind  = c["wind_speed_10m"] | 0.0f;
  weather.valid = true;
  weather.fetched = timeEpoch();
  return true;
}

// WiFi nyala -> sinkron jam (NTP) -> ambil cuaca -> WiFi mati lagi.
bool netRefresh(bool doWeather, const char** err) {
  static const char* dummy;
  if (!err) err = &dummy;
  *err = "";
  if (cfg.ssid.length() == 0) { *err = "WiFi belum diatur"; return false; }
  if (!wifiConnect(12000))    { wifiOff(); *err = "WiFi gagal"; return false; }

  bool timeOk = ntpSync(8000);
  bool wxOk = true;
  const char* wxErr = "";
  if (doWeather) wxOk = fetchWeather(&wxErr);
  wifiOff();

  if (!timeOk)   *err = "NTP gagal";
  else if (!wxOk) *err = wxErr;
  return timeOk && wxOk;
}
