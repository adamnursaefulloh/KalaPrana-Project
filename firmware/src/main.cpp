#include "app.h"
#if ENABLE_LIGHT_SLEEP
#include "esp_sleep.h"
#include "driver/gpio.h"
#endif

// ======================================================================
//  KALAPRANA - jam tangan DIY ESP32-C3
//   Tombol kiri (pin 3)  : layar sebelumnya   | tahan : kembali ke layar 1
//   Tombol kanan (pin 10): layar berikutnya   | tahan 2 detik : web setup (HP)
//   Sentuh (pin 1)       : aksi per layar
// ======================================================================

Adafruit_SSD1306 oled(OLED_W, OLED_H, &Wire, -1);

static const Screen* const SCREENS[NUM_SCREENS] = {
  &screenHome, &screenHeart, &screenAnalog, &screenWeather, &screenEyes, &screenGame
};

static uint8_t  cur = 0;
static bool     screenOn = true;
static uint32_t lastActivity = 0, lastFrame = 0, navToastUntil = 0, ignoreUntil = 0;

void oledSetBrightness(uint8_t v) {
  oled.ssd1306_command(SSD1306_SETCONTRAST);
  oled.ssd1306_command(v);
}

void oledPower(bool on) {
  oled.ssd1306_command(on ? SSD1306_DISPLAYON : SSD1306_DISPLAYOFF);
  screenOn = on;
}

static void gotoScreen(uint8_t idx) {
  if (hr.state == HR_MEASURING) hrCancel();       // jangan biarkan sensor menyala di layar lain
  cur = idx % NUM_SCREENS;
  SCREENS[cur]->enter();
  soundPlay(SND_NAV);
  navToastUntil = millis() + 700;
  lastFrame = 0;
}

static void drawNavToast() {
  if ((int32_t)(navToastUntil - millis()) <= 0) return;
  char b[32];
  snprintf(b, sizeof(b), "< %d/%d %s >", cur + 1, NUM_SCREENS, SCREENS[cur]->name);
  oled.fillRect(0, 54, 128, 10, SSD1306_BLACK);
  oled.drawFastHLine(0, 54, 128, SSD1306_WHITE);
  uiTextCenter(b, 64, 56, 1);
}

static void splash() {
  for (int i = 0; i <= 24; i++) {                   // garis denyut berjalan
    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    uiTextCenter("KALAPRANA", 64, 8, 2);
    uiTextCenter("waktu & denyut", 64, 28, 1);
    int x = 0, y = 50;
    static const int8_t ecg[] = {0, 0, 0, -2, 0, 0, 6, -12, 14, -4, 0, 0, 0, 2, 0, 0};
    for (int k = 0; k < i * 5 && x < 127; k++) {
      int ny = 50 - ecg[(k / 2) % 16];
      oled.drawLine(x, y, x + 1, ny, SSD1306_WHITE);
      x++; y = ny;
    }
    oled.display();
    delay(35);
  }
}

static void drawMsg(const char* l1, const char* l2) {
  oled.clearDisplay();
  uiTextCenter(l1, 64, 16, 2);
  uiTextCenter(l2, 64, 44, 1);
  oled.display();
}

#if ENABLE_LIGHT_SLEEP
static void lightSleepStep() {
  gpio_wakeup_enable((gpio_num_t)PIN_BTN_LEFT, GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PIN_BTN_RIGHT, GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PIN_TOUCH, GPIO_INTR_HIGH_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_sleep_enable_timer_wakeup(500000);            // bangun tiap 0,5 dtk untuk cek alarm
  esp_light_sleep_start();
}
#endif

void setup() {
  setCpuFrequencyMhz(80);
  Serial.begin(115200);

  settingsLoad();
  timeInit();
  inputInit();
  soundInit();

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED tidak terdeteksi (alamat 0x3C). Cek kabel SDA/SCL dan VCC.");
  }
  oledSetBrightness(cfg.brightness);

  splash();
  soundPlay(SND_START);

  if (!hrInit()) Serial.println("MAX30102 tidak terdeteksi (alamat 0x57).");
  batteryUpdate(true);

  if (cfg.ssid.length() > 0) {                      // sinkron jam + cuaca saat nyala
    drawMsg("Sinkron", "WiFi + waktu + cuaca");
    const char* err = "";
    bool ok = netRefresh(true, &err);
    if (!ok) Serial.printf("Sinkron gagal: %s\n", err);
    inputReset();
  }

  lastActivity = millis();
  SCREENS[cur]->enter();
}

void loop() {
  uint32_t now = millis();
  InputState in;
  inputPoll(in);
  soundUpdate();
  hrUpdate();
  batteryUpdate();

  if (alarmCheck()) {                               // alarm berbunyi
    lastActivity = millis();
    ignoreUntil = lastActivity + 500;
    lastFrame = 0;
    return;
  }

  // ---------- layar mati: input pertama hanya membangunkan ----------
  if (!screenOn) {
    if (in.activity) {
      oledPower(true);
      lastActivity = now;
      ignoreUntil = now + 650;                      // abaikan sisa gestur yang sama
      lastFrame = 0;
    } else {
#if ENABLE_LIGHT_SLEEP
      if (!inputAnyDown() && hr.state != HR_MEASURING) { lightSleepStep(); return; }
#endif
      delay(25);
    }
    return;
  }

  if (now < ignoreUntil) {
    in.left = in.right = BE_NONE;
    in.touch = TE_NONE;
    in.touchEdge = false;
  }
  if (in.activity) lastActivity = now;

  // ---------- navigasi ----------
  if (in.left == BE_SHORT)       gotoScreen(cur + NUM_SCREENS - 1);
  else if (in.left == BE_LONG)   gotoScreen(0);
  else if (in.right == BE_SHORT) gotoScreen(cur + 1);
  else if (in.right == BE_LONG) {
    if (hr.state == HR_MEASURING) hrCancel();
    soundPlay(SND_CLICK);
    webSetupRun();
    lastActivity = millis();
    ignoreUntil = lastActivity + 400;
    SCREENS[cur]->enter();
    lastFrame = 0;
    return;
  }

  const Screen& s = *SCREENS[cur];
  s.update(now, in);

  // ---------- gambar ----------
  if (now - lastFrame >= s.frameMs) {
    lastFrame = now;
    s.draw();
    drawNavToast();
    uiToastDraw();
    oled.display();
  }

  // ---------- layar mati otomatis ----------
  bool busy = s.busy && s.busy();
  if (!busy && cfg.screenTimeout > 0 &&
      now - lastActivity > (uint32_t)cfg.screenTimeout * 1000UL) {
    oledPower(false);
  }
  delay(2);
}
