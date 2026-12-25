# KALAPRANA — jam tangan DIY ESP32-C3 (PlatformIO)

Waktu + denyut (kala + prana). 6 layar OLED, 2 tombol, 1 sensor sentuh, web setup lewat HP.

> Bukan alat medis. BPM dari MAX30102 hanya untuk hobi/eksperimen.

## 1. Komponen
ESP32-C3 Super Mini · OLED 0.96" SSD1306 I2C (0x3C) · MAX30102 (0x57) · 2 push button · TTP223 · buzzer pasif · LiPo 500 mAh + modul charger · (opsional) 2 resistor 100 kΩ untuk baca baterai.

## 2. Wiring
| Komponen | Pin modul | ESP32-C3 |
|---|---|---|
| OLED | SDA / SCL | GPIO8 / GPIO9 |
| MAX30102 | SDA / SCL (bus I2C sama) | GPIO8 / GPIO9 |
| Tombol KIRI | satu kaki → GND | GPIO3 |
| Tombol KANAN | satu kaki → GND | GPIO10 |
| Sensor sentuh TTP223 | OUT | GPIO1 (aktif HIGH) |
| Buzzer pasif | + (kaki lain ke GND) | GPIO4 |
| Baterai (opsional) | divider 100k/100k dari B+ ke GND, titik tengah | GPIO0 |

VCC OLED, MAX30102, dan TTP223 ke 3V3 (atau 5V sesuai modul yang kamu pakai — cek modulnya; kalau OLED/MAX30102 dari 5V, pastikan logika I2C tetap 3,3 V). Semua GND disatukan. Pull-up tombol memakai INPUT_PULLUP internal.

**Divider baterai:** persen baterai di layar 1 butuh divider ini. Kalau tidak dipasang, ubah di `platformio.ini` menjadi `-DHAS_BAT_DIVIDER=0`; jam tetap jalan, persen baterai disembunyikan.

Catatan PCB: cek lagi label SDA/SCL pin OLED di PCB KiCad-mu agar sesuai tabel di atas.

## 3. Build & upload
1. Pasang VS Code + ekstensi **PlatformIO IDE**.
2. Buka folder `kalaprana`.
3. Colok USB, tekan **Upload** (panah →). Library terunduh otomatis.
4. Jika port tidak muncul: tahan BOOT, colok USB, lepas BOOT, lalu upload ulang.
5. Monitor serial 115200 untuk log.

`web/index.html` otomatis dijadikan `include/webpage.h` saat build (`tools/embed_web.py`). Edit tampilan web cukup di `web/index.html`.

## 4. Kontrol
- **Tombol kiri (pin 3)**: layar sebelumnya · tahan 0,9 dtk = kembali ke layar 1
- **Tombol kanan (pin 10)**: layar berikutnya · tahan 2 dtk = **web setup**
- **Sentuh (pin 1)**: aksi tiap layar (tap 1–4x, atau tahan)
- Layar mati otomatis; sentuhan/tombol pertama hanya membangunkan.

| # | Layar | Sentuh |
|---|---|---|
| 1 | Beranda: tanggal, baterai %, jam besar, info bawah | 1x ganti info (cuaca/BPM/volt/zona) · tahan: alarm on/off |
| 2 | Detak jantung (hati berdenyut → hasil BPM) | 1x mulai/batal · 2x riwayat |
| 3 | Jam analog | 1x ganti gaya (3) · tahan: jarum detik |
| 4 | Jam + cuaca (gaya foto referensi) | 1x update via WiFi · 2x detail |
| 5 | Mata robot | 1x bingung · 2x kaget · 3x marah · 4x cinta · tahan senang · diam lama ngantuk |
| 6 | Game Dino Run | sentuh = lompat (tahan lebih tinggi) |

Cara ukur BPM: tempel sensor ke ujung jari/pergelangan dengan tekanan ringan, diam, lalu sentuh 1x. Hasil muncul saat 6 denyut stabil (maks 35 dtk).

## 5. Web setup (HP)
1. Tahan tombol kanan 2 detik.
2. HP konek WiFi **Kalaprana** (sandi `kalaprana`).
3. Buka **http://192.168.4.1**.
4. Atur: jam (sinkron dari HP), alarm, kecerahan, timeout layar, bunyi, 24 jam, °F, zona waktu, lokasi cuaca, WiFi rumah, tes bunyi, reset.
5. Keluar: tekan tombol/sentuh di jam (otomatis tutup setelah 5 menit).

Jika WiFi rumah diisi, jam akan sinkron NTP dan cuaca (Open-Meteo, tanpa API key) diambil saat nyala dan saat layar 4 disentuh 1x. Tanpa WiFi, jam diatur dari HP dan berjalan dari RTC internal (bisa melenceng; reset jika baterai habis).

Membuka `web/index.html` di komputer menampilkan **mode DEMO** untuk preview.

## 6. Penyetelan
- `HR_IR_THRESHOLD` (config.h): naikkan bila "tanpa kontak" salah deteksi, turunkan bila kulit gelap/jari tipis.
- `HR_LED_BRIGHTNESS`: terang LED sensor (lebih tinggi = lebih akurat, lebih boros).
- `ENABLE_LIGHT_SLEEP`: default 0. Set 1 untuk hemat baterai (eksperimental; layar mati → light sleep, bangun tiap 0,5 dtk).
- Suhu yang tampil adalah **suhu cuaca internet**, bukan sensor di jam.

## 7. Troubleshooting
| Masalah | Cek |
|---|---|
| OLED kosong | alamat 0x3C, SDA/SCL tertukar, VCC |
| BPM selalu gagal | sensor menempel? naikkan kecerahan LED; cahaya luar |
| Sentuh tidak respons | TTP223 OUT ke GPIO1, VCC; mode aktif HIGH |
| Persen baterai ngawur | divider belum dipasang → `HAS_BAT_DIVIDER=0` |
| Web tidak terbuka | pastikan HP tidak memakai data seluler otomatis; matikan "auto-switch" |
| Jam salah | atur ulang di web / isi WiFi untuk NTP |

## 8. Struktur
`src/main.cpp` loop & navigasi · `screen_*.cpp` 6 layar · `heart.cpp` sensor · `web_setup.cpp` server · `weather.cpp` NTP+cuaca · `sound.cpp` buzzer · `input.cpp` tombol/sentuh · `battery.cpp` · `alarm.cpp` · `settings.cpp`.
