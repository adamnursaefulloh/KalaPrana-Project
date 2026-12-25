# Kalaprana

**Jam tangan digital DIY berbasis ESP32-C3 dengan pemantau detak jantung MAX30102.**
*Kala* (waktu) + *prana* (napas, denyut). Proyek tugas besar Research Group RnEST Lab, S1 Teknik Komputer, Telkom University.

> Bukan alat medis. Nilai BPM dari MAX30102 hanya untuk hobi dan eksperimen.

<p align="center"><img src="assets/pcb-terpasang-atas.png" alt="Kalaprana terpasang" width="320"></p>

Repositori ini memuat PCB (KiCad), firmware (PlatformIO), dan laporan lengkap proyek.

```bash
git clone https://github.com/adamnursaefulloh/KalaPrana-Project.git
```

## Ringkasan

- 6 tampilan pada OLED 0,96": beranda, detak jantung, jam analog, jam + cuaca, mata robot, dan game Dino.
- 2 push button untuk pindah layar dan 1 sensor sentuh TTP223 untuk aksi di tiap layar.
- Pengukuran detak jantung dengan MAX30102 (PPG).
- Halaman web setup lewat HP: access point `Kalaprana`, buka `http://192.168.4.1`. Atur jam, alarm, kecerahan, dan WiFi tanpa menulis ulang firmware.
- PCB dua layer 50 × 50 mm, tanpa via dan tanpa resistor, semua modul dipasang lewat header dan socket.
- Daya dari baterai LiPo 500 mAh dengan modul pengisi TP4056 (modul di luar PCB).

## Isi repositori

```
.
├── README.md
├── assets/                 foto, render 3D, dan diagram untuk README
├── KalaPrana PCB/          proyek KiCad (skematik + PCB)
└── firmware/               proyek PlatformIO
    ├── platformio.ini
    ├── include/            config.h, app.h, webpage.h (dibuat otomatis)
    ├── src/                main.cpp, screen_*.cpp, heart.cpp, web_setup.cpp, ...
    ├── tools/embed_web.py  mengubah web/index.html menjadi include/webpage.h
    └── web/index.html      halaman web setup
```

## Komponen

| Komponen | Keterangan |
|---|---|
| Mikrokontroler | ESP32-C3 Super Mini |
| Layar | OLED SSD1306 0,96" I2C, alamat 0x3C |
| Sensor detak jantung | Modul MAX30102, I2C, alamat 0x57 |
| Input | 2 push button 6 mm, sensor sentuh TTP223 |
| Output | Buzzer pasif, layar OLED |
| Daya | LiPo 3,7 V 500 mAh + modul TP4056 |

## Wiring (sesuai PCB)

Pin ESP32-C3 sama dengan konstanta di [`firmware/include/config.h`](firmware/include/config.h).

| Pin | Fungsi | Terhubung ke | Mode |
|---|---|---|---|
| GPIO1 | `TOUCH` | Keluaran TTP223 (aktif HIGH) | Input |
| GPIO3 | `BTN_LEFT` | Push button kiri ke GND | Input pull-up |
| GPIO4 | `BUZZER` | Buzzer pasif (+) | Output PWM |
| GPIO8 | `SDA` | OLED dan MAX30102 | I2C |
| GPIO9 | `SCL` | OLED dan MAX30102 | I2C |
| GPIO10 | `BTN_RIGHT` | Push button kanan ke GND | Input pull-up |
| 3V3 | Daya 3,3 V | VIN MAX30102 dan VCC TTP223 | Keluaran regulator |
| 5V | Daya masuk | Pin header `M+` (OUT+ modul TP4056) dan VCC OLED | Tegangan baterai 3,0 sampai 4,2 V |
| GND | Ground | Semua modul, pin header `M-` (OUT- modul TP4056) | Ground plane di layer bawah |

GPIO0, GPIO2, GPIO5, GPIO6, GPIO7, GPIO20, GPIO21, dan pin INT MAX30102 tidak dipakai.
PCB tidak memakai resistor. Karena itu firmware dikompilasi dengan `-DHAS_BAT_DIVIDER=0` (tanpa pembacaan tegangan baterai).

## Build dan upload

1. Pasang VS Code dan ekstensi **PlatformIO IDE**.
2. Buka folder `firmware/`.
3. Colok USB dan tekan **Upload**. Library terunduh otomatis.
4. Jika port tidak muncul: tahan BOOT, colok USB, lepas BOOT, lalu upload ulang.
5. Monitor serial 115200 untuk log.

Jika build gagal dengan `CreateProcess: No such file or directory` di Windows yang nama penggunanya berspasi, jalankan `setx PLATFORMIO_CORE_DIR C:\pio`, tutup VS Code, lalu buka lagi.

`web/index.html` diubah otomatis menjadi `include/webpage.h` saat build oleh `tools/embed_web.py`. Edit tampilan web cukup di `web/index.html`.

## Kontrol

- **Tombol kiri (GPIO3):** layar sebelumnya. Tahan 0,9 detik untuk kembali ke layar 1.
- **Tombol kanan (GPIO10):** layar berikutnya. Tahan 2 detik untuk membuka web setup.
- **Sensor sentuh (GPIO1):** aksi tiap layar (ketuk 1 sampai 4 kali, atau tahan).
- Layar mati otomatis. Sentuhan atau tombol pertama hanya membangunkan layar.

| # | Layar | Sentuh |
|---|---|---|
| 1 | Beranda: tanggal, jam besar, info bawah | 1x ganti info, tahan: alarm on/off |
| 2 | Detak jantung | 1x mulai/batal, 2x riwayat |
| 3 | Jam analog | 1x ganti gaya, tahan: jarum detik |
| 4 | Jam + cuaca | 1x update lewat WiFi, 2x detail |
| 5 | Mata robot | 1x sampai 4x ekspresi berbeda, tahan: senang |
| 6 | Game Dino Run | Sentuh untuk lompat |

Cara ukur BPM: tempel sensor ke ujung jari dengan tekanan ringan, diam, lalu sentuh 1x. Hasil muncul setelah 6 denyut stabil (maksimal 35 detik).

## Web setup (HP)

1. Tahan tombol kanan 2 detik.
2. Sambungkan HP ke WiFi **Kalaprana** (sandi `kalaprana`).
3. Buka **http://192.168.4.1**.
4. Atur jam, alarm, kecerahan, timeout layar, bunyi, format 24 jam, satuan suhu, zona waktu, lokasi cuaca, dan WiFi rumah.
5. Keluar dengan menekan tombol atau menyentuh sensor di jam. Web setup menutup sendiri setelah 5 menit.

Jika WiFi rumah diisi, jam menyinkronkan waktu lewat NTP dan mengambil cuaca dari Open-Meteo (tanpa API key). Membuka `firmware/web/index.html` di komputer menampilkan mode DEMO untuk pratinjau.

## Penyetelan

- `HR_IR_THRESHOLD` (`config.h`): naikkan bila deteksi "tanpa kontak" salah, turunkan untuk kulit gelap atau jari tipis.
- `HR_LED_BRIGHTNESS`: kecerahan LED sensor. Lebih tinggi lebih akurat tetapi lebih boros.
- `ENABLE_LIGHT_SLEEP`: default 0. Set 1 untuk hemat baterai (eksperimental).
- Suhu yang tampil adalah suhu cuaca dari internet, bukan dari sensor di jam.

## Catatan keselamatan baterai

Modul TP4056 bawaan biasanya mengisi dengan arus 1 A (resistor Rprog 1,2 kΩ). Itu setara 2C untuk baterai 500 mAh. Ganti Rprog dengan 2,4 kΩ agar arus pengisian sekitar 500 mA (rumus: I (mA) = 1200 / Rprog (kΩ)).

## Troubleshooting

| Masalah | Cek |
|---|---|
| OLED kosong | Alamat 0x3C, SDA/SCL tertukar, VCC |
| BPM selalu gagal | Sensor menempel? Naikkan kecerahan LED, kurangi cahaya luar |
| Sentuh tidak merespons | OUT TTP223 ke GPIO1, VCC, mode aktif HIGH |
| Web setup muncul sendiri saat nyala | Cek sambungan tombol kanan ke GPIO10 dan GND |
| Web tidak terbuka | Matikan fitur auto-switch ke data seluler di HP |
| Jam salah | Atur ulang di web setup atau isi WiFi untuk NTP |

---

# Laporan Tugas Besar

Bagian berikut adalah isi laporan tugas besar, dikonversi dari dokumen Word. Teks dalam tanda kurung siku, misalnya `[isi]`, belum diisi.

## Bab I. Pendahuluan

### 1.1 Latar Belakang

Mikrokontroler kini menjadi komponen sentral pada teknologi wearable. Seiring berkembangnya sistem ini, bentuk fisik dan integrasi fungsi ikut menentukan kualitas desain \[1\]. Jam tangan adalah wearable yang paling sering dipakai. Selain menunjukkan waktu, jam tangan modern menampilkan tanggal, cuaca, dan alarm, dan sebagian memantau detak jantung pemakainya.

Jam tangan pintar komersial dijual dalam bentuk jadi. Fiturnya tetap dan perangkat lunaknya tertutup, jadi pengguna sulit mempelajari cara kerjanya atau mengubah tampilannya. Beberapa peneliti memilih jalur terbuka, misalnya dengan membuat smartwatch IoT dari teknologi terbuka untuk mengumpulkan data kenyamanan termal \[2\]. Dengan jalur ini, perancang menentukan sendiri sensor, tampilan, dan perilaku perangkat.

Penulis memilih modul ESP32-C3 karena modul ini memuat prosesor RISC-V single-core dengan WiFi 2,4 GHz dan Bluetooth Low Energy \[1\]. WiFi bawaan membuat jam bisa menyajikan halaman web pengaturan lewat mode access point. Pengguna mengatur waktu, alarm, dan jaringan WiFi dari HP, tanpa modul tambahan dan tanpa mengunggah ulang program. Sensor MAX30102 mengukur detak jantung dengan prinsip photoplethysmography (PPG) dan terhubung ke mikrokontroler lewat I2C. Prototipe berbasis IoT juga sudah dipakai untuk memantau sistem secara langsung, misalnya sistem energi fotovoltaik \[4\].

Breadboard dan kabel jumper cukup untuk uji awal, tetapi tidak cocok untuk perangkat yang dikenakan. Rakitannya besar, sambungannya mudah lepas, dan tampilannya berantakan. Printed Circuit Board (PCB) menyatukan seluruh komponen dalam satu papan yang kecil, kokoh, dan bisa dibuat ulang. Perangkat ESP32 terbuka mencapai kemampuan reproduksi lewat dokumentasi berisi instruksi perakitan, referensi skematik, panduan pengoperasian, dan diagram pin \[3\]. Proyek ini mengikuti pola itu dengan skematik, layout PCB, firmware, dan dokumentasi lengkap.

Penulis merancang PCB untuk jam tangan digital bernama Kalaprana. Jam ini memakai ESP32-C3 Super Mini, layar OLED 0,96 inci, sensor detak jantung MAX30102, dua tombol navigasi, satu sensor sentuh TTP223, buzzer pasif, dan baterai LiPo 500 mAh dengan modul pengisi daya. Enam tampilan tersedia: beranda, pengukuran detak jantung, jam analog, jam dengan cuaca, animasi mata robot, dan permainan. PCB berukuran 5 cm × 5 cm dengan dua layer, digambar di KiCad. Firmware ditulis dengan PlatformIO.

### 1.2 Rumusan Masalah

Dari latar belakang tersebut, proyek ini merumuskan tiga masalah.

1.  Bagaimana merancang skematik dan layout PCB dua layer berukuran 5 cm × 5 cm yang menyatukan ESP32-C3, layar OLED, sensor MAX30102, tombol, sensor sentuh, buzzer, dan modul baterai?

2.  Bagaimana mengembangkan firmware yang menampilkan enam tampilan pada layar OLED dan mengukur detak jantung dengan sensor MAX30102?

3.  Bagaimana menyediakan pengaturan jam, alarm, dan WiFi lewat halaman web di HP tanpa koneksi internet?

### 1.3 Tujuan

Setiap tujuan di bawah ini menjawab satu rumusan masalah.

1.  Merancang skematik dan layout PCB dua layer 5 cm × 5 cm yang lolos pemeriksaan ERC dan DRC.

2.  Membuat firmware dengan PlatformIO yang menjalankan enam tampilan dan mengukur detak jantung.

3.  Membuat halaman web setup yang disajikan langsung oleh jam lewat mode access point dan bisa dibuka dari HP.

### 1.4 Batasan Masalah

Proyek ini dibatasi pada hal berikut.

1.  Sistem bekerja pada tegangan baterai 3,0 sampai 4,2 V dan tegangan 3,3 V dari regulator. Daya 5 V dari USB hanya dipakai untuk mengisi baterai.

2.  PCB berukuran 5 cm × 5 cm, dua layer, dirancang di KiCad.

3.  Mikrokontroler adalah modul ESP32-C3 Super Mini. Layar OLED 0,96 inci dan MAX30102 memakai I2C. Input berupa dua tombol dan satu sensor sentuh TTP223. Output berupa layar OLED dan buzzer pasif.

4.  Firmware memakai PlatformIO dengan framework Arduino dan menyediakan enam tampilan.

5.  Nilai detak jantung hanya untuk hobi dan pembelajaran, bukan alat ukur medis.

6.  Suhu dan cuaca berasal dari layanan internet lewat WiFi, karena jam tidak punya sensor suhu.

7.  Pengujian mencakup fungsi tampilan, pengukuran detak jantung, dan akses halaman web setup.

### 1.5 Manfaat

Proyek ini memberi manfaat berikut.

1.  Bagi penulis: menambah pemahaman tentang perancangan PCB, pemrograman mikrokontroler, dan integrasi sensor.

2.  Bagi research group: menjadi contoh proyek wearable yang bisa dikembangkan lebih lanjut.

3.  Bagi pengguna: menyediakan jam tangan digital yang fiturnya bisa dipelajari dan diubah sesuai kebutuhan.

## Bab II. Dasar Teori

### 2.1 Printed Circuit Board (PCB)

PCB adalah papan yang menopang komponen elektronik secara mekanis dan menghubungkannya secara listrik lewat jalur tembaga. Jalur tembaga menggantikan kabel, sehingga rangkaian menjadi lebih kecil, lebih kokoh, dan sama persis setiap kali dibuat.

PCB dibedakan menurut jumlah lapisan tembaganya. PCB satu sisi punya tembaga di satu sisi papan. PCB dua layer punya tembaga di kedua sisi dan menghubungkannya lewat via. PCB multilayer menumpuk empat lapisan tembaga atau lebih, dan umum dipakai pada rangkaian padat atau berkecepatan tinggi. Proyek ini memakai PCB dua layer karena komponennya sedikit dan semua jalur muat di dua sisi papan.

<p align="center"><em>Gambar 2.1 menunjukkan bagian-bagian PCB. Substrat FR-4 menjadi dasar papan dan memberi kekuatan mekanis. Lapisan tembaga membentuk jalur dan pad. Solder mask menutup jalur agar solder hanya menempel di pad. Silkscreen mencetak label komponen. Via menghubungkan jalur antar layer, dan lubang (hole) menerima kaki komponen through-hole. Proyek ini memakai FR-4 setebal 1,6 mm dengan tembaga 1 oz.</em></p>

> *Gambar menyusul: Tempel gambar lapisan PCB (cantumkan sumber)*

<p align="center"><em>Gambar 2.1 Struktur lapisan PCB</em></p>

### 2.2 Komponen Utama

Jam ini memakai tujuh kelompok komponen. Tabel 2.1 merangkum fungsi, tegangan kerja, dan arus maksimum masing-masing. Angka arus untuk OLED, buzzer, tombol, dan puncak WiFi adalah perkiraan tipikal.

ESP32-C3 Super Mini adalah papan kecil dengan chip ESP32-C3. Chip ini memuat prosesor RISC-V single-core, WiFi 802.11 b/g/n 2,4 GHz, dan Bluetooth 5 LE \[5\]. Penulis memilihnya karena ukurannya kecil dan WiFi bawaannya cukup untuk menyajikan halaman web pengaturan tanpa modul tambahan. Papan ini juga menyediakan pin I2C dan GPIO untuk semua komponen lain.

MAX30102 adalah modul optik yang memuat LED merah dan inframerah, fotodetektor, dan elektronik penyaring cahaya sekitar \[6\]. IC ini memakai catu 1,8 V untuk rangkaian dalam dan catu 3,3 V terpisah untuk LED \[6\]. Sensor membaca denyut dari perubahan penyerapan cahaya oleh aliran darah (photoplethysmography). Mode pemantau detak jantung memakai daya di bawah 1 mW, dan arus saat shutdown hanya 0,7 µA \[6\].

Layar OLED 0,96 inci beresolusi 128 × 64 piksel memakai pengendali SSD1306 \[7\]. Pengendali ini membawa RAM tampilan, osilator, dan kontrol kecerahan 256 tingkat \[7\]. OLED memancarkan cahaya sendiri, jadi tidak butuh backlight. Layar terhubung lewat I2C pada alamat 0x3C.

TTP223 mendeteksi sentuhan kapasitif untuk satu tombol dan bekerja pada tegangan 2,0 sampai 5,5 V \[8\]. Sensor ini menjadi input ketiga jam. Firmware membaca satu sentuhan, dua sentuhan, sampai empat sentuhan, dan sentuhan yang ditahan, lalu menjalankan aksi berbeda di tiap layar.

Buzzer pasif tidak punya osilator internal. Mikrokontroler harus mengirim sinyal berfrekuensi, sehingga satu buzzer bisa membunyikan beberapa nada. Firmware memakai keluaran PWM (LEDC) pada GPIO4 untuk alarm dan efek bunyi.

Dua push button menggerakkan navigasi layar. Satu kaki tiap tombol terhubung ke pin GPIO dan kaki lainnya ke GND. Resistor pull-up internal ESP32-C3 menjaga pin tetap HIGH sampai tombol ditekan.

Baterai LiPo 500 mAh memberi daya jam. Modul TP4056 mengisinya dengan metode constant-current/constant-voltage sampai tegangan 4,2 V \[9\].

<p align="center"><em>Tabel 2.1 Komponen utama dan spesifikasinya</em></p>

| **Komponen**          | **Fungsi**                 | **Tegangan kerja**        | **Arus maks.**                |
|-----------------------|----------------------------|---------------------------|-------------------------------|
| ESP32-C3 Super Mini   | Mikrokontroler, WiFi, I2C  | 3,3 V (regulator onboard) | ± 350 mA (puncak WiFi)        |
| MAX30102              | Sensor detak jantung (PPG) | 1,8 V IC; 3,3 V LED       | ± 50 mA (puncak LED)          |
| OLED SSD1306 0,96"    | Layar tampilan             | 3,3 – 5 V (modul)         | ± 20 mA                       |
| TTP223                | Sensor sentuh              | 2,0 – 5,5 V               | \< 1 mA                       |
| Buzzer pasif          | Alarm dan efek bunyi       | 3,3 V                     | ± 30 mA                       |
| Push button (2)       | Navigasi layar             | 3,3 V (pull-up internal)  | \< 0,1 mA                     |
| TP4056 + LiPo 500 mAh | Pengisian dan sumber daya  | 4,2 V (pengisian)         | 1 A (pengisian, Rprog 1,2 kΩ) |

### 2.3 Catu Daya dan Regulator Tegangan

Jam bekerja dari satu sel baterai LiPo. Tegangannya turun dari 4,2 V saat penuh ke sekitar 3,0 V saat kosong. Modul TP4056 mengisi baterai dari USB 5 V. Keluaran OUT+ modul mengikuti tegangan baterai dan masuk ke pin 5V ESP32-C3 Super Mini.

Chip ESP32-C3 bekerja pada 3,3 V. Papan ESP32-C3 Super Mini menurunkan tegangan masukan ke 3,3 V dengan regulator LDO (low-dropout). LDO bekerja seperti resistor variabel yang membuang selisih tegangan masukan dan keluaran sebagai panas. Daya yang hilang adalah P = (Vin − Vout) × I. Keluaran 3,3 V dari pin 3V3 mencatu MAX30102 dan TTP223.

Penulis memilih LDO daripada konverter buck karena tiga alasan. LDO tidak butuh induktor, jadi tidak menimbulkan derau switching di dekat sensor optik. Selisih tegangan baterai ke 3,3 V kecil, paling besar 0,9 V, sehingga panas yang terbuang kecil. Papan sudah menyediakannya. Kekurangannya muncul saat baterai mendekati 3,3 V ditambah tegangan dropout: keluaran regulator ikut turun dan jam mati.

TP4056 adalah IC pengisi linear constant-current/constant-voltage untuk satu sel Li-ion dengan tegangan akhir 4,2 V \[9\]. Resistor Rprog menentukan arus pengisian: I (mA) = 1200 / Rprog (kΩ). Rprog 1,2 kΩ menghasilkan 1000 mA, dan Rprog 2,4 kΩ menghasilkan 500 mA \[9\].

### 2.4 Hukum Ohm dan Daya Listrik

Hukum Ohm menyatakan bahwa tegangan pada sebuah hambatan sebanding dengan arus yang melewatinya. Daya yang terpakai adalah hasil kali tegangan dan arus. Bab III memakai kedua rumus berikut untuk menghitung anggaran daya dan disipasi regulator.

$$V = I \times R,\ \ \ P = V \times I$$

Pada rumus tersebut, V adalah tegangan (volt), I arus (ampere), R hambatan (ohm), dan P daya (watt).

Rancangan ini tidak memakai resistor pada PCB, sehingga hukum Ohm tidak dipakai untuk menentukan nilai resistor. Rumus daya menghitung beban tiap komponen dan panas pada regulator LDO. Regulator yang menurunkan 4,2 V ke 3,3 V pada arus 0,4312 A membuang daya P = (4,2 − 3,3) × 0,4312 = 0,388 W.

### 2.5 Perangkat Lunak Desain PCB

KiCad adalah perangkat lunak desain elektronik sumber terbuka. Paketnya mencakup editor skematik, editor PCB, pemeriksa aturan listrik (ERC) dan aturan desain (DRC), penampil 3D, dan ekspor file Gerber. Penulis memakai KiCad versi \[isi versi\]. Penulis memilihnya karena tiga hal: KiCad gratis tanpa batas ukuran papan atau jumlah komponen, ERC dan DRC mendeteksi kesalahan sebelum papan dipesan, dan file Gerber yang dihasilkannya diterima vendor fabrikasi PCB.

## Bab III. Perancangan Sistem

### 3.1 Alat dan Bahan

Proyek ini memakai alat desain, solder, dan ukur yang terdaftar di Tabel 3.1. Tabel 3.2 mendaftar komponen beserta nilai, footprint, jumlah, dan harganya. Kalaprana memakai modul jadi untuk mikrokontroler, sensor, pengisi baterai, dan layar. PCB menyatukan modul-modul itu dengan jalur tembaga. Gambar 3.1 memuat foto alat dan komponen.

<p align="center"><em>Tabel 3.1 Alat yang digunakan</em></p>

| **No** | **Alat**                         | **Fungsi**                        |
|--------|----------------------------------|-----------------------------------|
| 1      | Laptop dan software desain PCB   | Mendesain skematik dan layout     |
| 2      | Solder dan timah                 | Menyolder komponen                |
| 3      | Multimeter                       | Mengukur tegangan dan kontinuitas |
| 4      | Solder sucker / desoldering wick | Melepas solderan                  |
| 5      | Tang potong                      | Memotong kaki komponen            |
| 6      | Flux                             | Memperbaiki kualitas solderan     |
| 7      | Power supply                     | Sumber daya pengujian             |

<p align="center"><em>Tabel 3.2 Bahan (Bill of Materials)</em></p>

| **Ref**        | **Komponen**         | **Nilai / tipe**           | **Footprint**                       | **Jml** | **Harga (Rp)** |
|----------------|----------------------|----------------------------|-------------------------------------|---------|----------------|
| U1             | Mikrokontroler       | ESP32-C3 Super Mini        | ESP32-C3_SUPERMINI_TH               | 1       | \[harga\]      |
| MAX30102       | Sensor detak jantung | Modul MAX30102             | PinHeader_1x05_P2.54mm              | 1       | \[harga\]      |
| OLED1          | Layar                | OLED SSD1306 0,96" I2C     | PinSocket_1x04_P2.54mm              | 1       | \[harga\]      |
| Touchsensor1   | Sensor sentuh        | Modul TTP223               | PinSocket_1x03_P2.54mm (horizontal) | 1       | \[harga\]      |
| BZ1            | Buzzer               | Buzzer pasif               | Buzzer_D14mm_H7mm_P10mm             | 1       | \[harga\]      |
| PushButton1, 2 | Push button          | Tact switch 6 mm           | SW_PUSH_6mm                         | 2       | \[harga\]      |
| M+1, M-1       | Konektor daya        | Pin header 1 pin           | PinHeader_1x01_P2.00mm              | 2       | \[harga\]      |
| \-             | Pengisi baterai      | Modul TP4056 (di luar PCB) | \-                                  | 1       | \[harga\]      |
| \-             | Baterai              | LiPo 3,7 V 500 mAh         | \-                                  | 1       | \[harga\]      |
| PCB            | Papan PCB            | FR-4, 2 layer, 50 × 50 mm  | \-                                  | 1       | \[harga\]      |

> *Gambar menyusul: Foto alat / Foto komponen*

<p align="center"><em>Gambar 3.1 Alat dan bahan</em></p>

### 3.2 Spesifikasi Sistem

<p align="center"><em>Tabel 3.3 merangkum spesifikasi yang menjadi acuan perancangan. Baterai LiPo menjadi sumber daya utama. Port USB hanya mengisi baterai lewat modul TP4056. Arus maksimum 0,45 A berasal dari anggaran daya pada Tabel 3.4.</em></p>

<p align="center"><em>Tabel 3.3 Spesifikasi sistem</em></p>

| **Parameter**    | **Spesifikasi**                                                          |
|------------------|--------------------------------------------------------------------------|
| Tegangan masukan | 5 V DC (USB, hanya untuk mengisi baterai)                                |
| Tegangan kerja   | 3,3 V (ESP32-C3, MAX30102, TTP223) dan 3,0 – 4,2 V dari baterai (OLED)   |
| Arus maksimum    | 0,45 A (kondisi terburuk, Tabel 3.4)                                     |
| Input            | Dua push button, sensor sentuh TTP223, sensor detak jantung MAX30102     |
| Output           | Layar OLED 0,96" dan buzzer pasif                                        |
| Komunikasi       | I2C (OLED dan MAX30102), WiFi 2,4 GHz (web setup dan sinkronisasi waktu) |

### 3.3 Diagram Blok Sistem

<p align="center"><em>Gambar 3.2 menunjukkan empat blok sistem. Blok catu daya terdiri atas konektor USB 5 V, modul TP4056, baterai LiPo 500 mAh, dan regulator LDO 3,3 V pada papan ESP32-C3 Super Mini. Modul TP4056 mengisi baterai. Baterai mencatu regulator dan layar OLED. Regulator mencatu mikrokontroler, MAX30102, dan TTP223.</em></p>

Blok input memuat dua push button, sensor sentuh TTP223, dan sensor MAX30102. Tombol memilih layar. Sensor sentuh menjalankan aksi pada layar aktif. MAX30102 mengirim data cahaya merah dan inframerah lewat I2C untuk menghitung detak jantung.

Blok pemroses adalah ESP32-C3 yang berjalan pada 80 MHz. Mikrokontroler ini membaca input, menjalankan enam layar, menghitung detak jantung, dan melayani halaman web setup.

Blok output terdiri atas layar OLED I2C 0x3C, buzzer pasif, dan halaman web setup yang dibuka dari HP lewat WiFi.

<p align="center"><img src="assets/blok-diagram.png" alt="Diagram blok sistem" width="700"></p>

<p align="center"><em>Gambar 3.2 Diagram blok sistem</em></p>

### 3.4 Flowchart Cara Kerja Alat

<p align="center"><em>Gambar 3.3 menunjukkan alur kerja firmware. Saat dinyalakan, firmware memuat pengaturan tersimpan, mengaktifkan tombol, buzzer, OLED, dan MAX30102, lalu menampilkan splash. Bila nama WiFi sudah tersimpan, jam menyinkronkan waktu dan cuaca.</em></p>

Setelah itu firmware mengulang satu putaran utama. Putaran membaca tombol dan sensor sentuh, lalu memeriksa empat kondisi berurutan. Alarm yang aktif membunyikan buzzer. Layar yang mati menyala pada input pertama. Tombol kanan yang ditahan 2 detik membuka web setup, yang menutup lewat tombol, sentuhan, atau batas 5 menit. Tombol kiri atau kanan yang ditekan mengganti layar.

Bila tidak ada kondisi itu, firmware menjalankan aksi sentuh pada layar aktif dan menggambar ulang layar. OLED mati bila tidak ada aktivitas lebih lama dari batas waktu pada pengaturan.

<p align="center"><img src="assets/flowchart.png" alt="Flowchart cara kerja alat" width="460"></p>

<p align="center"><em>Gambar 3.3 Flowchart cara kerja alat</em></p>

### 3.5 Distribusi dan Pembagian Tegangan

Jam memakai dua jalur tegangan. Jalur baterai (VBAT) bertegangan 3,0 sampai 4,2 V dan mencatu regulator onboard serta layar OLED. Jalur 3,3 V keluar dari regulator ke pin 3V3, lalu mencatu ESP32-C3, MAX30102, TTP223, tombol, dan buzzer lewat pin GPIO. Tegangan 5 V dari USB hanya masuk ke modul TP4056 saat pengisian. Papan ESP32-C3 menerima 5 V langsung hanya saat penulis mencolok USB untuk pemrograman.

#### 3.5.1 Kebutuhan Tegangan dan Arus

<p align="center"><em>Tabel 3.4 mendata tegangan dan arus tiap beban. Arus ESP32-C3, OLED, buzzer, dan tombol adalah perkiraan tipikal, dan arus MAX30102 adalah puncak LED. Kondisi terburuk mengasumsikan semua beban aktif bersamaan. Total daya 1,50 W, atau 1,95 W dengan cadangan 30%. Total arus 451 mA, atau 587 mA dengan cadangan 30%.</em></p>

<p align="center"><em>Tabel 3.4 Anggaran daya (power budget)</em></p>

| **Beban**            | **V (V)** | **I (mA)** | **Jml** | **P (mW)** |
|----------------------|-----------|------------|---------|------------|
| ESP32-C3 Super Mini  | 3,3       | 350        | 1       | 1155       |
| MAX30102             | 3,3       | 50         | 1       | 165        |
| OLED SSD1306         | 3,7       | 20         | 1       | 74         |
| TTP223               | 3,3       | 1          | 1       | 3,3        |
| Buzzer pasif         | 3,3       | 30         | 1       | 99         |
| Push button          | 3,3       | 0,1        | 2       | 0,7        |
| Total                | \-        | 451,2      | \-      | 1497       |
| Total + cadangan 30% | \-        | 586,6      | \-      | 1946       |

$$P_{total} = \sum(V \times I \times jumlah)$$

#### 3.5.2 Perhitungan Regulator

Jalur 3,3 V mencatu ESP32-C3, MAX30102, TTP223, buzzer, dan tombol. Arus totalnya 350 + 50 + 1 + 30 + 0,2 = 431,2 mA. OLED tidak termasuk karena memakai jalur baterai.

Disipasi regulator mengikuti rumus P = (Vin − Vout) × I. Pada baterai penuh (Vin = 4,2 V), P = (4,2 − 3,3) × 0,4312 = 0,388 W. Pada tegangan nominal 3,7 V, P = (3,7 − 3,3) × 0,4312 = 0,172 W. Disipasi terbesar terjadi saat baterai penuh dan semua beban aktif.

Arus beban 431,2 mA mencapai 86% dari arus maksimum regulator onboard, yaitu 500 mA \[cek datasheet regulator papan\]. Dengan cadangan 30%, arus menjadi 560,6 mA dan melampaui batas itu. Kondisi ini tidak terjadi dalam pemakaian normal. Firmware membatalkan pengukuran denyut sebelum membuka web setup dan menyinkronkan WiFi saat boot, sehingga WiFi dan LED sensor tidak menyala bersamaan. Tanpa LED sensor, arus puncak menjadi 350 + 1 + 30 + 0,2 = 381,2 mA, atau 76% dari 500 mA, dan 495,6 mA dengan cadangan 30%.

#### 3.5.3 Pembagi Tegangan

Rancangan ini tidak memakai pembagi tegangan. Mikrokontroler tidak membaca tegangan baterai, sehingga PCB tidak punya jalur ADC.

#### 3.5.4 Resistor Pembatas Arus LED

Rancangan ini tidak memakai LED indikator pada PCB dan tidak memakai resistor, sehingga tidak ada resistor pembatas arus LED yang perlu dihitung. LED pengisian pada modul TP4056 sudah memiliki resistor dari pembuat modul.

$$R = \frac{V_{s} - V_{f}}{I_{f}}$$

### 3.6 Desain Skematik

<p align="center"><em>Gambar 3.4 menampilkan skematik lengkap yang penulis gambar di KiCad. Subbab berikut menjelaskan setiap blok.</em></p>

> *Gambar menyusul: Tempel ekspor skematik lengkap*

<p align="center"><em>Gambar 3.4 Skematik keseluruhan</em></p>

#### 3.6.1 Blok Catu Daya

Blok catu daya memuat modul TP4056 dan baterai BT1, yang berada di luar PCB. USB 5 V masuk ke modul TP4056, yang mengisi baterai lewat pin B+ dan B−. Resistor Rprog pada modul menetapkan arus pengisian sebesar \[isi\] mA. Pin OUT+ dan OUT− modul tersambung ke pin header M+1 dan M-1 pada PCB. Jalur M+1 menuju pin 5V papan ESP32-C3 dan pin VCC layar OLED. Jalur M-1 menuju ground. Regulator LDO pada papan ESP32-C3 mengubah tegangan itu menjadi 3,3 V, yang keluar dari pin 3V3 ke MAX30102 dan TTP223. \[Sebutkan kapasitor atau proteksi tambahan bila ada di skematik.\]

> *Gambar menyusul: Potongan skematik catu daya*

<p align="center"><em>Gambar 3.5 Skematik blok catu daya</em></p>

#### 3.6.2 Blok Mikrokontroler

Papan ESP32-C3 Super Mini sudah memuat rangkaian reset, boot, kristal, kapasitor decoupling, dan konektor USB untuk pemrograman. Skematik karena itu hanya menggambar pin papan dan sambungannya ke modul lain.

> *Gambar menyusul: Potongan skematik mikrokontroler*

<p align="center"><em>Gambar 3.6 Skematik blok mikrokontroler</em></p>

#### 3.6.3 Blok Input dan Output

PushButton1 (GPIO3) dan PushButton2 (GPIO10) menghubungkan pin ke GND saat ditekan. Resistor pull-up internal ESP32-C3 menjaga pin tetap HIGH, sehingga skematik tidak memakai resistor pull-up luar. Keluaran TTP223 terhubung ke GPIO1 dan bernilai HIGH saat disentuh. Buzzer BZ1 terhubung langsung ke GPIO4 tanpa transistor driver dan dikendalikan sinyal PWM. Pin SCL (GPIO9) dan SDA (GPIO8) membawa bus I2C ke OLED (alamat 0x3C) dan MAX30102 (alamat 0x57). Resistor pull-up I2C umumnya sudah terpasang pada modul layar dan sensor.

> *Gambar menyusul: Potongan skematik input / Potongan skematik output*

<p align="center"><em>Gambar 3.7 Skematik blok input dan output</em></p>

#### 3.6.4 Pemetaan Pin

<p align="center"><em>Tabel 3.5 mendata pin ESP32-C3 yang dipakai. Nomor pin sama dengan konstanta pada file config.h di firmware.</em></p>

<p align="center"><em>Tabel 3.5 Pemetaan pin mikrokontroler</em></p>

| **Pin** | **Nama net** | **Terhubung ke**           | **Mode**        |
|---------|--------------|----------------------------|-----------------|
| GPIO1   | TOUCH        | Touchsensor1, pin OUT      | Input           |
| GPIO3   | BTN_LEFT     | PushButton1 (tombol kiri)  | Input (pull-up) |
| GPIO4   | BUZZER       | BZ1, pin +                 | Output (PWM)    |
| GPIO8   | SDA          | OLED1 dan MAX30102         | I2C             |
| GPIO9   | SCL          | OLED1 dan MAX30102         | I2C             |
| GPIO10  | BTN_RIGHT    | PushButton2 (tombol kanan) | Input (pull-up) |

### 3.7 Desain Layout PCB

#### 3.7.1 Spesifikasi Desain

<p align="center"><em>Tabel 3.6 memuat aturan desain PCB yang dipakai di KiCad. Semua jalur selebar 0,5 mm. Lebar ini membawa sekitar 1,4 A pada kenaikan suhu 10 °C menurut IPC-2221, jauh di atas arus puncak 0,45 A. PCB tidak memakai via, karena pad through-hole sudah menghubungkan layer atas dan bawah.</em></p>

<p align="center"><em>Tabel 3.6 Spesifikasi desain PCB</em></p>

| **Parameter**         | **Nilai**                                   |
|-----------------------|---------------------------------------------|
| Ukuran papan          | 50 × 50 mm                                  |
| Jumlah layer          | 2 (F.Cu dan B.Cu)                           |
| Material dan tebal    | FR-4, 1,6 mm                                |
| Tebal tembaga         | 1 oz                                        |
| Lebar jalur sinyal    | 0,5 mm                                      |
| Lebar jalur daya      | 0,5 mm                                      |
| Clearance minimum     | 0,2 mm (bawaan KiCad); 0,5 mm pada zona GND |
| Diameter / lubang via | Tidak ada via                               |

#### 3.7.2 Penempatan Komponen dan Routing

Semua komponen berada di sisi atas papan dan memakai footprint through-hole. ESP32-C3 Super Mini berada di kiri tengah. Layar OLED berdiri di kiri atas. MAX30102 dan sensor sentuh TTP223 berada di kanan atas, dan buzzer di kanan tengah. Dua push button berjajar di tepi bawah supaya mudah ditekan. Pin header M+1 dan M-1 berada di tepi atas dan menerima daya dari modul TP4056.

Layer atas membawa 25 segmen jalur dan layer bawah membawa 31 segmen. Jalur daya dan sinyal sama lebar, yaitu 0,5 mm. Layer bawah juga memuat ground plane berupa zona tembaga GND seluas papan dengan clearance 0,5 mm. Semua pin GND tersambung ke plane itu: GND ESP32-C3, OLED, MAX30102, TTP223, buzzer, kedua tombol, dan pin M-1.

Enam lubang M3 berdiameter 3,2 mm menjadi titik pemasangan, empat di sudut papan dan dua di sisi kiri. Gambar 3.8 menampilkan layer atas (a) dan layer bawah (b).

> *Gambar menyusul: Layer atas (F.Cu) / Layer bawah (B.Cu)*

<p align="center"><em>Gambar 3.8 Layout PCB (a) layer atas (b) layer bawah</em></p>

#### 3.7.3 Pemeriksaan ERC dan DRC

Penulis menjalankan ERC pada skematik dan DRC pada PCB di KiCad. ERC memeriksa sambungan pin, pin yang menggantung, dan konflik tipe pin. DRC memeriksa clearance, lebar jalur, tumpang tindih footprint, dan koneksi yang belum tersambung. Gambar 3.9 menunjukkan hasil akhir keduanya.

ERC pertama menemukan 5 error. Tiga error berupa pin daya masukan U1 (5V, 3V3, dan GND) yang tidak dicatu pin keluaran daya, karena daya masuk lewat konektor pin biasa. Dua error berupa pin yang tidak tersambung, antara lain pin 1 pada J4. Penulis memasang simbol PWR_FLAG pada net 5V, 3V3, dan GND, lalu memasang No Connect flag pada pin yang memang tidak dipakai. ERC ulang selesai dengan \[0\] error dan \[0\] peringatan.

Pin GPIO0, GPIO2, GPIO5, GPIO6, GPIO7, GPIO20, dan GPIO21 pada ESP32-C3 serta pin 5 (INT) pada MAX30102 sengaja tidak tersambung, karena firmware tidak memakainya.

DRC pertama menemukan 6 pelanggaran dan 2 koneksi putus. Empat pelanggaran berupa courtyard ESP32-C3 yang tumpang tindih dengan lubang pemasangan H6 dan H8, dan pad through-hole yang jatuh di dalam courtyard lubang itu. Dua lainnya berupa tombol PushButton1 yang bertumpuk dengan H8. Penulis memindahkan H6, menghapus H8, dan menyambung jalur yang putus. DRC ulang selesai dengan 0 pelanggaran, 0 item tidak terhubung, 0 error, dan 0 peringatan.

> *Gambar menyusul: Screenshot ERC / Screenshot DRC*

<p align="center"><em>Gambar 3.9 Hasil ERC dan DRC</em></p>

#### 3.7.4 Tampilan 3D

Penulis memakai penampil 3D KiCad untuk memeriksa bentuk papan sebelum dipesan. Gambar 3.10 menampilkan papan 50 × 50 mm dari atas (a) dan dari bawah (b). Tampak atas memperlihatkan posisi ESP32-C3 Super Mini, layar OLED, MAX30102, TTP223, buzzer, dan dua push button, serta enam lubang pemasangan M3. Tampak bawah memperlihatkan ground plane dan jalur layer bawah. Dari tampilan ini penulis memastikan tinggi komponen tidak saling bertabrakan, dan buzzer, tombol, serta header sensor mudah dijangkau. \[Sebutkan temuan lain dari penampil 3D, bila ada.\]

<p align="center"><img src="assets/3d-atas.png" width="300"> <img src="assets/3d-bawah.png" width="300"></p>

<p align="center"><em>Gambar 3.10 Tampilan 3D PCB (a) atas (b) bawah</em></p>

## Bab IV. Implementasi dan Pembahasan

### 4.1 Fabrikasi PCB

Penulis mengekspor file Gerber dan file bor dari KiCad, lalu memesan PCB di \[nama vendor\]. Spesifikasi pesanan adalah dua layer, FR-4 setebal 1,6 mm, tembaga 1 oz, ukuran 50 × 50 mm, finishing \[HASL / ENIG\], dan solder mask \[warna\]. Penulis memesan \[jumlah\] keping dengan biaya Rp \[total\], sudah termasuk ongkos kirim.

### 4.2 Foto Hasil PCB

<p align="center"><em>Gambar 4.1 menampilkan PCB kosong dari atas dan bawah sebelum penyolderan. Gambar 4.2 menampilkan PCB setelah penulis menyolder header, socket, buzzer, dan push button, lalu memasang modul ESP32-C3 Super Mini, OLED, MAX30102, dan TTP223.</em></p>

<p align="center"><img src="assets/pcb-kosong-atas.png" width="300"> <img src="assets/pcb-kosong-bawah.png" width="300"></p>

<p align="center"><em>Gambar 4.1 PCB sebelum penyolderan (a) atas (b) bawah</em></p>

<p align="center"><img src="assets/pcb-terpasang-atas.png" width="300"></p>
> *Foto tampak bawah PCB terpasang menyusul.*

<p align="center"><em>Gambar 4.2 PCB setelah penyolderan (a) atas (b) bawah</em></p>

### 4.3 Program Firmware

Firmware ditulis dengan PlatformIO memakai framework Arduino untuk ESP32-C3. Pustaka yang dipakai adalah Adafruit SSD1306 dan Adafruit GFX untuk layar, SparkFun MAX3010x untuk sensor detak jantung, dan ArduinoJson untuk halaman web setup. Program terbagi ke dalam beberapa berkas. Berkas main.cpp memuat setup dan putaran utama serta navigasi layar. Enam berkas screen\_\*.cpp menggambar tiap layar. Berkas heart.cpp menghitung detak jantung dari sensor, input.cpp membaca tombol dan sensor sentuh, sound.cpp menjalankan buzzer, alarm.cpp memeriksa alarm, weather.cpp menyinkronkan waktu dan cuaca, settings.cpp menyimpan pengaturan di memori flash, dan web_setup.cpp menjalankan halaman pengaturan lewat WiFi. Seluruh program tersedia di GitHub pada tautan berikut.

Seluruh kode ada di folder [`firmware/`](firmware/) dan dicantumkan lengkap pada bagian [Kode Firmware](#kode-firmware) di bawah.

### 4.4 Analisis dan Pembahasan

PCB yang dihasilkan sesuai dengan rancangan. Ukuran papan 50 × 50 mm, jumlah layer dua, dan semua pin mikrokontroler sesuai Tabel 3.5. DRC selesai tanpa pelanggaran. Seluruh komponen terpasang pada footprint-nya, dan modul dapat dilepas karena memakai header dan socket.

Pengujian menunjukkan enam layar berjalan sesuai rancangan, pengukuran detak jantung stabil, dan halaman web setup dapat dibuka dari HP. \[Isi hasil uji: perbandingan BPM dengan pembanding, arus yang terukur, dan lama pemakaian baterai.\]

Rancangan ini punya tiga kelebihan. Modul yang bisa dilepas memudahkan penggantian komponen yang rusak. PCB tanpa via dan tanpa resistor menyederhanakan fabrikasi dan penyolderan. Ground plane di layer bawah menjaga semua pin GND tersambung rapi.

Rancangan ini juga punya kekurangan. PCB tidak punya saklar daya, sehingga jam menyala selama baterai tersambung. Mikrokontroler tidak membaca tegangan baterai, jadi jam tidak bisa menampilkan sisa daya. Papan berukuran 50 × 50 mm dan memakai buzzer berdiameter 14 mm, sehingga lebih besar dari jam tangan biasa. Arus pengisian modul TP4056 harus disetel sesuai kapasitas baterai dengan mengganti resistor Rprog.

### 4.5 Kendala dan Solusi

<p align="center"><em>Tabel 4.1 mencatat kendala selama pengerjaan, penyebab, dan solusinya.</em></p>

<p align="center"><em>Tabel 4.1 Kendala dan solusi</em></p>

| **No** | **Kendala**                                                                  | **Penyebab**                                                                                                           | **Solusi**                                                                                            |
|--------|------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------|
| 1      | Build PlatformIO gagal dengan pesan CreateProcess: No such file or directory | Nama pengguna Windows memuat spasi, sehingga path folder PlatformIO tidak terbaca                                      | Mengatur variabel PLATFORMIO_CORE_DIR ke C:\pio dengan perintah setx                                  |
| 2      | ERC melaporkan 5 error                                                       | Pin daya masukan U1 tidak dicatu pin keluaran daya, dan dua pin tidak dipakai belum diberi tanda                       | Memasang simbol PWR_FLAG pada net 5V, 3V3, dan GND, serta No Connect flag pada pin yang tidak dipakai |
| 3      | DRC melaporkan 6 pelanggaran dan 2 koneksi putus                             | Courtyard ESP32-C3 dan tombol tumpang tindih dengan lubang pemasangan H6 dan H8, serta ada jalur yang belum tersambung | Memindahkan H6, menghapus H8, dan menyambung jalur yang putus                                         |
| 4      | Layar web setup muncul sendiri saat jam dinyalakan                           | Tombol kanan terbaca tertekan terus, diduga karena salah sambung kabel \[konfirmasi\]                                  | Memeriksa dan memperbaiki sambungan tombol kanan ke GPIO10 dan GND                                    |
| 5      | Arus pengisian modul TP4056 terlalu besar untuk baterai 500 mAh              | Resistor Rprog bawaan modul 1,2 kΩ menghasilkan 1 A, atau 2C                                                           | Mengganti Rprog dengan 2,4 kΩ agar arus menjadi sekitar 500 mA \[konfirmasi\]                         |

## Bab V. Penutup

### 5.1 Kesimpulan

Berdasarkan hasil perancangan dan pengujian, penulis menarik tiga kesimpulan yang menjawab rumusan masalah.

1.  PCB dua layer berukuran 5 cm × 5 cm berhasil dirancang di KiCad. Papan menyatukan ESP32-C3 Super Mini, layar OLED, MAX30102, TTP223, buzzer, dua push button, dan modul daya lewat header dan socket. DRC selesai dengan 0 pelanggaran, dan ERC selesai dengan \[0\] error.

2.  Firmware yang dibuat dengan PlatformIO menjalankan enam tampilan pada layar OLED dan mengukur detak jantung dengan MAX30102. Pengujian menunjukkan semua tampilan berjalan sesuai rancangan dan hasil pengukuran detak jantung stabil. \[Isi selisih rata-rata BPM terhadap alat pembanding, bila ada.\]

3.  Jam menyajikan halaman web setup lewat access point bernama Kalaprana. HP membuka halaman itu di alamat 192.168.4.1 tanpa koneksi internet, dan pengguna mengatur jam, alarm, dan WiFi dari sana.

### 5.2 Saran

Penulis mengusulkan lima saran untuk pengembangan PCB berikutnya.

Pertama, tambahkan saklar daya pada jalur baterai agar jam bisa dimatikan tanpa melepas baterai.

Kedua, tambahkan pembagi tegangan dari baterai ke pin ADC, misalnya GPIO0 yang sekarang kosong, agar jam bisa menampilkan sisa daya baterai.

Ketiga, pasang rangkaian pengisi baterai langsung pada PCB dengan konektor baterai dan proteksi, serta setel arus pengisian sekitar 500 mA untuk baterai 500 mAh.

Keempat, catu layar OLED dari jalur 3,3 V agar tegangan sinyal I2C sama dengan tegangan pin ESP32-C3.

Kelima, ganti modul dengan komponen SMD dan chip ESP32-C3 langsung di papan, serta pakai buzzer yang lebih kecil, agar ukuran papan cocok dengan pergelangan tangan.

## Daftar Pustaka

\[1\] L. Alkhoury, T. Moore, P. Swissler, N. J. Hill, S. A. Shah, dan M. Kam, “TinZr: A compact wireless ESP32-C3 platform for multi-modal physiological sensor integration and data acquisition,” *HardwareX*, vol. 28, e00833, 2026. doi: 10.1016/j.ohx.2026.e00833.

\[2\] J. Landa, G. Barrios, dan G. Huelsz, “IoT smartwatch based on open technologies for the collection of thermal comfort data,” *HardwareX*, vol. 22, e00633, 2025. doi: 10.1016/j.ohx.2025.e00633.

\[3\] A. D. Blanco-Jáquez, D. A. Martínez-Cruz, M. T. Alarcón-Herrera, A. E. Marín-Celestino, dan L. I. Valenzuela-García, “ESPiezometer: ESP32-based field tool for installation and validation of piezometric sensors for groundwater level monitoring,” *HardwareX*, vol. 26, e00773, 2026. doi: 10.1016/j.ohx.2026.e00773.

\[4\] N. Rouibah, A. El Hammoumi, A. Bouttout, S. Haddad, S. Oukaci, A. Limam, dan M. Benghanem, “Smart monitoring of photovoltaic energy systems: An IoT-based prototype approach,” *Scientific African*, vol. 30, e02973, 2025. doi: 10.1016/j.sciaf.2025.e02973.

\[5\] Espressif Systems, “ESP32-C3 series datasheet,” v2.4, t.t. \[Online\]. Tersedia: https://www.espressif.com/documentation/esp32-c3_datasheet_en.pdf. \[Diakses: 25 Desember 2026\].

\[6\] Maxim Integrated, “MAX30102 high-sensitivity pulse oximeter and heart-rate sensor for wearable health datasheet,” 2018. \[Online\]. Tersedia: https://www.analog.com/media/en/technical-documentation/data-sheets/max30102.pdf. \[Diakses: 25 Desember 2026\].

\[7\] Solomon Systech, “SSD1306 128 × 64 dot matrix OLED/PLED segment/common driver with controller datasheet,” rev. 1.1, 2008. \[Online\]. Tersedia: https://academy.cba.mit.edu/classes/output_devices/OLED/SSD1306.pdf. \[Diakses: 25 Desember 2026\].

\[8\] Tontek Design Technology, “TTP223-BA6 1 key touch pad detector IC datasheet,” t.t. \[Online\]. Tersedia: https://datasheetspdf.com/datasheet/TTP223N-BA6.html. \[Diakses: 25 Desember 2026\].

\[9\] NanJing Top Power ASIC Corp., “TP4056 1A standalone linear Li-ion battery charger with thermal regulation in SOP-8 datasheet,” t.t. \[Online\]. Tersedia: https://www.mikrocontroller.net/attachment/480347/TP4056_Current.pdf. \[Diakses: 25 Desember 2026\].



---

## Kode Firmware

Kode yang sama tersedia sebagai file di folder [`firmware/`](firmware/). `include/webpage.h` dibuat otomatis dari `web/index.html` saat build, jadi tidak dicantumkan di sini.

<details>
<summary><code>platformio.ini</code></summary>

```ini
; Kalaprana - jam tangan DIY ESP32-C3 Super Mini
[env:kalaprana]
platform = espressif32@^6.9.0
board = esp32-c3-devkitm-1
framework = arduino
monitor_speed = 115200
upload_speed = 460800

build_flags =
  -DARDUINO_USB_MODE=1
  -DARDUINO_USB_CDC_ON_BOOT=1
  ; 1 = ada voltage divider baterai (2x100k) di GPIO0, 0 = tidak ada (PCB Kalaprana tidak memakai divider)
  -DHAS_BAT_DIVIDER=0
  ; 1 = light sleep saat layar mati (lebih hemat baterai). Coba setelah semua fitur jalan.
  -DENABLE_LIGHT_SLEEP=0

lib_deps =
  adafruit/Adafruit SSD1306@^2.5.9
  adafruit/Adafruit GFX Library@^1.11.9
  sparkfun/SparkFun MAX3010x Pulse and Proximity Sensor Library@^1.1.2
  bblanchon/ArduinoJson@^7.0.4

; mengubah web/index.html menjadi include/webpage.h sebelum kompilasi
extra_scripts = pre:tools/embed_web.py
```

</details>

<details>
<summary><code>include/config.h</code></summary>

```cpp
#pragma once
#include <Arduino.h>

#define FW_VERSION "1.0.0"

// ---------------- Pin (sesuai skematik/PCB) ----------------
#define PIN_SDA        8
#define PIN_SCL        9
#define PIN_BTN_LEFT   3    // pindah layar ke kiri
#define PIN_BTN_RIGHT  10   // pindah layar ke kanan
#define PIN_TOUCH      1    // sensor sentuh (aksi per layar)
#define PIN_BUZZER     4
#define PIN_BAT_ADC    0    // titik tengah voltage divider 2x100k

#define TOUCH_ACTIVE_LEVEL HIGH   // TTP223: HIGH saat disentuh

// ---------------- Opsi build (diatur di platformio.ini) ----------------
#ifndef HAS_BAT_DIVIDER
#define HAS_BAT_DIVIDER 1
#endif
#ifndef ENABLE_LIGHT_SLEEP
#define ENABLE_LIGHT_SLEEP 0
#endif

// ---------------- OLED ----------------
#define OLED_ADDR 0x3C
#define OLED_W    128
#define OLED_H    64

// ---------------- Baterai ----------------
#define BAT_DIVIDER_RATIO 2.0f   // 100k : 100k

// ---------------- WiFi setup (AP) ----------------
#define AP_SSID "Kalaprana"
#define AP_PASS "kalaprana"      // minimal 8 karakter
#define WEB_TIMEOUT_MS 300000UL  // web setup menutup sendiri setelah 5 menit

// ---------------- Detak jantung ----------------
#define HR_LED_BRIGHTNESS 0x3F   // naikkan kalau sinyal lemah (0x1F..0x7F)
#define HR_IR_THRESHOLD   30000  // di bawah ini dianggap tidak menempel
#define HR_TIMEOUT_MS     35000UL
#define HR_NO_CONTACT_MS  6000UL

// ---------------- Input ----------------
#define BTN_LONG_MS        900   // tahan kiri = kembali ke layar 1
#define BTN_WEB_MS         2000  // tahan kanan = web setup
#define TOUCH_HOLD_MS      600
#define TOUCH_TAP_GAP_MS   320

#define NUM_SCREENS 6
```

</details>

<details>
<summary><code>include/app.h</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/main.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/ui.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

#define WHITE SSD1306_WHITE
#define BLACK SSD1306_BLACK

int uiTextW(const char* s, uint8_t size) { return (int)strlen(s) * 6 * size; }

void uiTextCenter(const char* s, int cx, int y, uint8_t size) {
  oled.setTextSize(size);
  oled.setTextColor(WHITE);
  oled.setCursor(cx - uiTextW(s, size) / 2, y);
  oled.print(s);
}

void uiTextRight(const char* s, int xr, int y, uint8_t size) {
  oled.setTextSize(size);
  oled.setTextColor(WHITE);
  oled.setCursor(xr - uiTextW(s, size), y);
  oled.print(s);
}

// Ikon baterai 18x8. pct < 0 / tidak ada divider -> garis putus-putus.
void uiBattery(int x, int y, int pct, bool present) {
  oled.drawRect(x, y, 16, 8, WHITE);
  oled.fillRect(x + 16, y + 2, 2, 4, WHITE);
  if (!present) {
    oled.drawFastHLine(x + 4, y + 4, 8, WHITE);
    return;
  }
  bool blinkOff = (pct <= 15) && ((millis() / 500) % 2);
  int w = (pct * 12) / 100;
  if (pct > 0 && w < 1) w = 1;
  if (!blinkOff && w > 0) oled.fillRect(x + 2, y + 2, w, 4, WHITE);
}

static void heartShape(int cx, int cy, int r, uint16_t col) {
  int ly = cy - r / 2;
  oled.fillCircle(cx - r, ly, r, col);
  oled.fillCircle(cx + r, ly, r, col);
  oled.fillTriangle(cx - 2 * r, ly + 1, cx + 2 * r, ly + 1, cx, ly + (5 * r) / 2, col);
}

// Hati. fill=false -> hanya garis tepi. Lebar total 4r, tinggi ~3r.
void uiHeart(int cx, int cy, int r, bool fill) {
  heartShape(cx, cy, r, WHITE);
  if (!fill && r >= 4) heartShape(cx, cy + 1, r - 2, BLACK);
}

void uiDegree(int x, int y) { oled.drawCircle(x + 1, y + 1, 1, WHITE); }

static void cloudShape(int x, int y, uint16_t col, int grow) {
  oled.fillCircle(x + 5, y + 9, 3 + grow, col);
  oled.fillCircle(x + 9, y + 7, 4 + grow, col);
  oled.fillCircle(x + 12, y + 10, 3 + grow, col);
  oled.fillRect(x + 5, y + 10 - grow, 8, 4 + grow, col);
}

static void sunShape(int cx, int cy, int r, int rayIn, int rayOut) {
  oled.fillCircle(cx, cy, r, WHITE);
  for (int k = 0; k < 8; k++) {
    float a = k * 0.785398f;
    oled.drawLine(cx + (int)roundf(rayIn * cosf(a)), cy + (int)roundf(rayIn * sinf(a)),
                  cx + (int)roundf(rayOut * cosf(a)), cy + (int)roundf(rayOut * sinf(a)), WHITE);
  }
}

// Ikon cuaca 16x16
void uiWeatherIcon(int x, int y, WeatherIcon ic) {
  switch (ic) {
    case WI_SUN:
      sunShape(x + 8, y + 8, 3, 5, 7);
      break;
    case WI_PARTLY:
      sunShape(x + 5, y + 5, 2, 4, 5);
      cloudShape(x + 1, y + 1, BLACK, 1);
      cloudShape(x + 1, y + 1, WHITE, 0);
      break;
    case WI_CLOUD:
      cloudShape(x, y + 1, WHITE, 0);
      break;
    case WI_FOG:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawFastHLine(x + 2, y + 12, 12, WHITE);
      oled.drawFastHLine(x + 4, y + 15, 10, WHITE);
      break;
    case WI_RAIN:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawLine(x + 5, y + 12, x + 4, y + 15, WHITE);
      oled.drawLine(x + 9, y + 12, x + 8, y + 15, WHITE);
      oled.drawLine(x + 13, y + 12, x + 12, y + 15, WHITE);
      break;
    case WI_STORM:
      cloudShape(x, y - 2, WHITE, 0);
      oled.drawLine(x + 9, y + 11, x + 6, y + 14, WHITE);
      oled.drawLine(x + 6, y + 14, x + 10, y + 14, WHITE);
      oled.drawLine(x + 10, y + 14, x + 7, y + 17, WHITE);
      break;
    case WI_SNOW:
      cloudShape(x, y - 2, WHITE, 0);
      oled.fillRect(x + 4, y + 12, 2, 2, WHITE);
      oled.fillRect(x + 8, y + 14, 2, 2, WHITE);
      oled.fillRect(x + 12, y + 12, 2, 2, WHITE);
      break;
  }
}

void uiProgress(int x, int y, int w, int h, float frac) {
  if (frac < 0) frac = 0;
  if (frac > 1) frac = 1;
  oled.drawRect(x, y, w, h, WHITE);
  int fw = (int)((w - 2) * frac);
  if (fw > 0) oled.fillRect(x + 1, y + 1, fw, h - 2, WHITE);
}

// ---------------- Toast singkat di bawah layar ----------------
static char toastMsg[32] = "";
static uint32_t toastUntil = 0;

void uiToast(const char* msg, uint16_t ms) {
  strncpy(toastMsg, msg, sizeof(toastMsg) - 1);
  toastMsg[sizeof(toastMsg) - 1] = 0;
  toastUntil = millis() + ms;
}

bool uiToastActive() { return (int32_t)(toastUntil - millis()) > 0; }

void uiToastDraw() {
  if (!uiToastActive()) return;
  int w = uiTextW(toastMsg) + 12;
  if (w > 128) w = 128;
  int x = (128 - w) / 2;
  oled.fillRoundRect(x, 49, w, 14, 4, BLACK);
  oled.drawRoundRect(x, 49, w, 14, 4, WHITE);
  oled.setTextSize(1);
  oled.setTextColor(WHITE);
  oled.setCursor(x + 6, 52);
  oled.print(toastMsg);
}
```

</details>

<details>
<summary><code>src/input.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/sound.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/settings.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/timeutil.cpp</code></summary>

```cpp
#include "app.h"
#include <sys/time.h>

static const char* const DAY_S[7]  = {"MIN", "SEN", "SEL", "RAB", "KAM", "JUM", "SAB"};
static const char* const DAY_L[7]  = {"MINGGU", "SENIN", "SELASA", "RABU", "KAMIS", "JUMAT", "SABTU"};
static const char* const MON_S[12] = {"JAN", "FEB", "MAR", "APR", "MEI", "JUN",
                                      "JUL", "AGU", "SEP", "OKT", "NOV", "DES"};

const char* dayShort(int w)   { return DAY_S[(unsigned)w % 7]; }
const char* dayLong(int w)    { return DAY_L[(unsigned)w % 7]; }
const char* monthShort(int m) { return MON_S[(unsigned)m % 12]; }

// Bentuk string TZ POSIX dari offset menit. POSIX membalik tanda:
// UTC+7 ditulis "UTC-7", UTC-5:30 ditulis "UTC+5:30".
static void tzString(char* out, size_t n) {
  int off = cfg.tzMin;
  char sign = off > 0 ? '-' : '+';
  int a = abs(off);
  int h = a / 60, m = a % 60;
  if (off == 0)      snprintf(out, n, "UTC0");
  else if (m == 0)   snprintf(out, n, "UTC%c%d", sign, h);
  else               snprintf(out, n, "UTC%c%d:%02d", sign, h, m);
}

static char tzBuf[24] = "UTC-7";

void timeApplyTz() {
  tzString(tzBuf, sizeof(tzBuf));
  setenv("TZ", tzBuf, 1);
  tzset();
}

const char* timeTzString() { return tzBuf; }

void timeInit() { timeApplyTz(); }

time_t timeEpoch() { return time(nullptr); }

bool timeValid() { return timeEpoch() > 1700000000L; }   // lewat 14 Nov 2023

void timeNow(struct tm& t) {
  time_t n = timeEpoch();
  localtime_r(&n, &t);
}

void timeSetEpochMs(int64_t ms) {
  struct timeval tv;
  tv.tv_sec  = (time_t)(ms / 1000);
  tv.tv_usec = (suseconds_t)((ms % 1000) * 1000);
  settimeofday(&tv, nullptr);
}
```

</details>

<details>
<summary><code>src/alarm.cpp</code></summary>

```cpp
#include "app.h"

static long lastRungKey = -1;

// Alarm berbunyi sekali per menit yang cocok.
bool alarmCheck() {
  if (!cfg.alarmOn || !timeValid()) return false;
  struct tm t;
  timeNow(t);
  if (t.tm_hour != cfg.alarmH || t.tm_min != cfg.alarmM) return false;
  long key = (long)t.tm_yday * 1440L + t.tm_hour * 60 + t.tm_min;
  if (key == lastRungKey) return false;
  lastRungKey = key;
  alarmRing();
  return true;
}

// Berbunyi sampai ada sentuhan / tombol, maksimal 60 detik.
void alarmRing() {
  oledPower(true);
  while (inputAnyDown()) { delay(10); }        // tunggu input sebelumnya dilepas
  uint32_t t0 = millis(), lastBeep = 0;
  bool blink = false;

  while (millis() - t0 < 60000UL) {
    uint32_t now = millis();
    if (now - lastBeep >= 1200) {
      lastBeep = now;
      blink = !blink;
      soundPlay(SND_ALARM);

      struct tm t;
      timeNow(t);
      char buf[8];
      snprintf(buf, sizeof(buf), "%02d:%02d", t.tm_hour, t.tm_min);
      oled.clearDisplay();
      oled.setTextColor(SSD1306_WHITE);
      if (blink) oled.fillRoundRect(8, 4, 112, 24, 6, SSD1306_WHITE);
      else       oled.drawRoundRect(8, 4, 112, 24, 6, SSD1306_WHITE);
      oled.setTextSize(2);
      oled.setTextColor(blink ? SSD1306_BLACK : SSD1306_WHITE);
      oled.setCursor(24, 10);
      oled.print("ALARM!");
      oled.setTextColor(SSD1306_WHITE);
      uiTextCenter(buf, 64, 34, 3);
      uiTextCenter("sentuh untuk mati", 64, 57, 1);
      oled.display();
    }
    soundUpdate();
    if (inputAnyDown()) break;
    delay(5);
  }
  soundStop();
  while (inputAnyDown()) { delay(10); }
  inputReset();
}
```

</details>

<details>
<summary><code>src/battery.cpp</code></summary>

```cpp
#include "app.h"

// Voltage divider 2x100k dari BAT+ ke GPIO0 (ADC1).
// Persen baterai = perkiraan dari tegangan LiPo, bukan pengukuran kapasitas asli.

static float volts = 0;
static int   pct = -1;
static uint32_t lastRead = 0;

#if HAS_BAT_DIVIDER
// tegangan (V) -> persen, diinterpolasi linear antar titik
static const struct { float v; uint8_t p; } CURVE[] = {
  {3.30f, 0}, {3.50f, 5}, {3.65f, 15}, {3.73f, 30}, {3.80f, 45},
  {3.87f, 60}, {3.95f, 75}, {4.05f, 90}, {4.15f, 100}
};

static int voltsToPct(float v) {
  const int n = sizeof(CURVE) / sizeof(CURVE[0]);
  if (v <= CURVE[0].v) return 0;
  if (v >= CURVE[n - 1].v) return 100;
  for (int i = 1; i < n; i++) {
    if (v <= CURVE[i].v) {
      float t = (v - CURVE[i - 1].v) / (CURVE[i].v - CURVE[i - 1].v);
      return (int)(CURVE[i - 1].p + t * (CURVE[i].p - CURVE[i - 1].p) + 0.5f);
    }
  }
  return 100;
}
#endif

void batteryUpdate(bool force) {
#if HAS_BAT_DIVIDER
  uint32_t now = millis();
  if (!force && lastRead != 0 && now - lastRead < 10000) return;
  lastRead = now;

  analogSetPinAttenuation(PIN_BAT_ADC, ADC_11db);
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) { mv += analogReadMilliVolts(PIN_BAT_ADC); delayMicroseconds(300); }
  float v = (mv / 16.0f) * BAT_DIVIDER_RATIO / 1000.0f;

  volts = (volts == 0 || force) ? v : volts * 0.7f + v * 0.3f;   // haluskan
  pct = voltsToPct(volts);
#else
  (void)force;
#endif
}

int   batteryPercent() { return pct; }
float batteryVolts()   { return volts; }
bool  batteryPresent() { return HAS_BAT_DIVIDER && pct >= 0; }
```

</details>

<details>
<summary><code>src/heart.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/weather.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>src/web_setup.cpp</code></summary>

```cpp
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
  WiFi.softAP(AP_SSID, AP_PASS);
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
```

</details>

<details>
<summary><code>src/screen_home.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

// LAYAR 1 - Beranda
//  kiri atas : tanggal   | kanan atas : baterai
//  tengah    : jam besar + detik
//  bawah     : info (sentuh 1x ganti halaman info, tahan = alarm nyala/mati)

static uint8_t page = 0;
#define PAGES 4

static void enter() {}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    page = (page + 1) % PAGES;
    soundPlay(SND_CLICK);
  } else if (in.touch == TE_HOLD) {
    cfg.alarmOn = !cfg.alarmOn;
    settingsSaveAlarm();
    soundPlay(cfg.alarmOn ? SND_ON : SND_OFF);
    char b[28];
    if (cfg.alarmOn) snprintf(b, sizeof(b), "Alarm ON %02d:%02d", cfg.alarmH, cfg.alarmM);
    else snprintf(b, sizeof(b), "Alarm OFF");
    uiToast(b, 1200);
  }
}

static void printTemp(int x, int y) {
  oled.setCursor(x, y);
  oled.print((int)roundf(tempShown(weather.temp)));
  int cx = oled.getCursorX();
  uiDegree(cx, y);
  oled.setCursor(cx + 5, y);
  oled.print(cfg.fahrenheit ? "F " : "C ");
  oled.print(weatherText(weather.code));
}

static void draw() {
  struct tm t;
  timeNow(t);
  bool valid = timeValid();
  char b[32];

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);

  // --- tanggal (kiri atas)
  oled.setCursor(0, 0);
  if (valid) snprintf(b, sizeof(b), "%02d %s %04d", t.tm_mday, monthShort(t.tm_mon), t.tm_year + 1900);
  else snprintf(b, sizeof(b), "-- --- ----");
  oled.print(b);

  // --- baterai (kanan atas)
  uiBattery(110, 0, batteryPercent(), batteryPresent());
  if (batteryPresent()) {
    snprintf(b, sizeof(b), "%d%%", batteryPercent());
    uiTextRight(b, 106, 0);
  }

  // --- jam besar
  int hh = t.tm_hour;
  bool pm = hh >= 12;
  if (!cfg.h24) { hh %= 12; if (hh == 0) hh = 12; }
  if (valid) snprintf(b, sizeof(b), "%02d:%02d", hh, t.tm_min);
  else snprintf(b, sizeof(b), "--:--");
  oled.setTextSize(3);
  oled.setCursor(4, 14);
  oled.print(b);

  oled.setTextSize(2);
  oled.setCursor(100, cfg.h24 ? 22 : 25);
  if (valid) { snprintf(b, sizeof(b), "%02d", t.tm_sec); oled.print(b); }
  else oled.print("--");
  if (!cfg.h24) {
    oled.setTextSize(1);
    oled.setCursor(102, 14);
    oled.print(pm ? "PM" : "AM");
  }

  oled.drawFastHLine(4, 41, 120, SSD1306_WHITE);

  // --- info bawah
  oled.setTextSize(1);
  if (!valid) {
    oled.setCursor(0, 46);
    oled.print("Jam belum diatur");
    oled.setCursor(0, 56);
    oled.print("Tahan kanan 2 detik");
    return;
  }

  switch (page) {
    case 0:
      if (weather.valid) printTemp(0, 46);
      else { oled.setCursor(0, 46); oled.print("Cuaca: layar 4"); }
      oled.setCursor(0, 56);
      oled.print(dayLong(t.tm_wday));
      if (cfg.alarmOn) snprintf(b, sizeof(b), "ALM %02d:%02d", cfg.alarmH, cfg.alarmM);
      else snprintf(b, sizeof(b), "ALM MATI");
      uiTextRight(b, 128, 56);
      break;
    case 1:
      oled.setCursor(0, 46);
      oled.print("Detak terakhir");
      oled.setCursor(0, 56);
      if (cfg.lastBpm > 0) {
        time_t e = (time_t)cfg.lastBpmEpoch;
        struct tm tb;
        localtime_r(&e, &tb);
        snprintf(b, sizeof(b), "%d BPM  %02d:%02d", cfg.lastBpm, tb.tm_hour, tb.tm_min);
      } else snprintf(b, sizeof(b), "belum ada data");
      oled.print(b);
      break;
    case 2: {
      oled.setCursor(0, 46);
      if (batteryPresent()) snprintf(b, sizeof(b), "Baterai %.2fV", batteryVolts());
      else snprintf(b, sizeof(b), "Baterai: tanpa divider");
      oled.print(b);
      uint32_t s = millis() / 1000;
      oled.setCursor(0, 56);
      snprintf(b, sizeof(b), "Menyala %luj %lum", (unsigned long)(s / 3600), (unsigned long)((s / 60) % 60));
      oled.print(b);
      break;
    }
    default: {
      oled.setCursor(0, 46);
      int a = abs(cfg.tzMin), sg = cfg.tzMin < 0 ? '-' : '+';
      if (a % 60) snprintf(b, sizeof(b), "Zona UTC%c%d:%02d", sg, a / 60, a % 60);
      else snprintf(b, sizeof(b), "Zona UTC%c%d", sg, a / 60);
      oled.print(b);
      oled.setCursor(0, 56);
      if (cfg.ssid.length()) snprintf(b, sizeof(b), "WiFi %.15s", cfg.ssid.c_str());
      else snprintf(b, sizeof(b), "WiFi belum diatur");
      oled.print(b);
    }
  }
}

static bool busy() { return false; }

const Screen screenHome = {"BERANDA", enter, update, draw, 250, busy};
```

</details>

<details>
<summary><code>src/screen_heart.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

// LAYAR 2 - Detak jantung
//  sentuh 1x : mulai / batalkan     sentuh 2x : riwayat

static bool historyView = false;

static void enter() { historyView = false; }

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    historyView = false;
    if (hr.state == HR_MEASURING) { hrCancel(); soundPlay(SND_OFF); }
    else { hrStart(); if (hr.state == HR_MEASURING) soundPlay(SND_START); else soundPlay(SND_FAIL); }
  } else if (in.touch == TE_TAP2 && hr.state != HR_MEASURING) {
    historyView = !historyView;
    soundPlay(SND_CLICK);
  }
}

// ukuran denyut: membesar sebentar setiap detak
static int beatBump() {
  uint32_t dt = millis() - hr.beatAt;
  if (hr.beatAt == 0 || dt > 260) return 0;
  return dt < 90 ? 2 : (dt < 170 ? 1 : 0);
}

// hati yang berdenyut pelan mengikuti BPM (dipakai saat diam / hasil)
static int idleBump(int bpm) {
  uint32_t period = 60000UL / (bpm > 0 ? bpm : 60);
  uint32_t ph = millis() % period;
  return ph < 100 ? 2 : (ph < 200 ? 1 : 0);
}

static void drawWave(int top, int bottom) {
  int mid = (top + bottom) / 2;
  int amp = (bottom - top) / 2;
  int px = 0, py = mid;
  for (int i = 0; i < HR_WAVE_N; i++) {
    int idx = (hr.waveHead + i) % HR_WAVE_N;           // tertua -> terbaru
    int y = mid - (hr.wave[idx] * amp) / 20;
    int x = i * 2;
    if (i > 0) oled.drawLine(px, py, x, y, SSD1306_WHITE);
    px = x; py = y;
  }
  oled.drawLine(px, py, 127, py, SSD1306_WHITE);
}

static const char* statusText(int bpm) {
  if (bpm < 60) return "Rendah";
  if (bpm <= 100) return "Normal";
  return "Tinggi";
}

static void drawHistory() {
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("RIWAYAT BPM");
  oled.drawFastHLine(0, 9, 128, SSD1306_WHITE);

  int n = hr.histCount;
  if (n == 0 && cfg.lastBpm > 0) {                      // tampilkan hasil tersimpan
    hr.histBpm[0] = cfg.lastBpm;
    hr.histEpoch[0] = cfg.lastBpmEpoch;
    hr.histCount = n = 1;
  }
  if (n == 0) { uiTextCenter("Belum ada riwayat", 64, 30); return; }

  for (int i = 0; i < n; i++) {
    time_t e = (time_t)hr.histEpoch[i];
    struct tm tb;
    localtime_r(&e, &tb);
    char b[24];
    int y = 13 + i * 10;
    snprintf(b, sizeof(b), "%02d:%02d", tb.tm_hour, tb.tm_min);
    oled.setCursor(0, y);
    oled.print(b);
    snprintf(b, sizeof(b), "%3d", hr.histBpm[i]);
    oled.setCursor(40, y);
    oled.print(b);
    int w = (hr.histBpm[i] * 56) / 160;                 // batang: 160 BPM = penuh
    if (w > 56) w = 56;
    oled.fillRect(66, y + 1, w, 6, SSD1306_WHITE);
  }
}

static void draw() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);

  if (historyView && hr.state != HR_MEASURING) { drawHistory(); return; }

  char b[24];
  switch (hr.state) {
    case HR_IDLE: {
      uiTextCenter("DETAK JANTUNG", 64, 0);
      oled.drawFastHLine(0, 9, 128, SSD1306_WHITE);
      uiHeart(22, 32, 8 + idleBump(cfg.lastBpm) / 2, false);
      oled.setCursor(46, 18); oled.print("Tempel sensor");
      oled.setCursor(46, 28); oled.print("ke kulit lalu");
      oled.setCursor(46, 38); oled.print("sentuh layar");
      if (cfg.lastBpm > 0) snprintf(b, sizeof(b), "Terakhir: %d BPM", cfg.lastBpm);
      else snprintf(b, sizeof(b), "Belum ada data");
      uiTextCenter(b, 64, 55);
      break;
    }
    case HR_MEASURING: {
      float el = (millis() - hr.startMs) / (float)HR_TIMEOUT_MS;
      oled.setCursor(0, 0);
      oled.print("MENGUKUR");
      snprintf(b, sizeof(b), "%lus", (unsigned long)((HR_TIMEOUT_MS - (millis() - hr.startMs)) / 1000));
      uiTextRight(b, 128, 0);
      uiProgress(0, 10, 128, 4, el);

      uiHeart(18, 30, 6 + beatBump(), true);
      if (hr.live > 0) {
        snprintf(b, sizeof(b), "%d", hr.live);
        oled.setTextSize(3);
        oled.setCursor(46, 18);
        oled.print(b);
        oled.setTextSize(1);
        oled.setCursor(46 + (int)strlen(b) * 18 + 4, 32);
        oled.print("BPM");
      } else {
        oled.setCursor(46, 22);
        oled.print(hr.contact ? "Diam & tunggu" : "Tempel sensor");
        int dots = (millis() / 400) % 4;
        oled.setCursor(46, 33);
        for (int i = 0; i < dots; i++) oled.print(".");
      }
      oled.drawFastHLine(0, 42, 128, SSD1306_WHITE);
      if (hr.contact) drawWave(44, 63);
      else if ((millis() / 500) % 2) uiTextCenter("tempel ke kulit", 64, 50);
      break;
    }
    case HR_RESULT: {
      uiHeart(18, 28, 8 + idleBump(hr.result) / 2, true);
      snprintf(b, sizeof(b), "%d", hr.result);
      oled.setTextSize(4);
      oled.setCursor(46, 8);
      oled.print(b);
      oled.setTextSize(1);
      oled.setCursor(46 + (int)strlen(b) * 24 + 3, 28);
      oled.print("BPM");
      oled.setCursor(46, 44);
      oled.print(statusText(hr.result));
      uiTextCenter("1x ulang | 2x riwayat", 64, 56);
      break;
    }
    case HR_FAIL: {
      oled.drawCircle(18, 26, 12, SSD1306_WHITE);
      oled.setTextSize(3);
      oled.setCursor(13, 15);
      oled.print("!");
      oled.setTextSize(2);
      oled.setCursor(40, 12);
      oled.print("Gagal");
      oled.setTextSize(1);
      oled.setCursor(40, 32);
      oled.print(hr.failMsg);
      uiTextCenter("sentuh: coba lagi", 64, 54);
      break;
    }
  }
}

static bool busy() { return hr.state == HR_MEASURING; }

const Screen screenHeart = {"DETAK JANTUNG", enter, update, draw, 40, busy};
```

</details>

<details>
<summary><code>src/screen_analog.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

// LAYAR 3 - Jam analog (jarum ikut jam utama)
//  sentuh 1x : ganti gaya   |   tahan : jarum detik nyala / mati

#define W SSD1306_WHITE
#define B SSD1306_BLACK
#define TWO_PI_F 6.2831853f

static uint8_t style = 0;          // 0 tengah + tanggal, 1 kiri + digital, 2 angka besar
static bool showSec = true;
#define STYLES 3

static void enter() {}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    style = (style + 1) % STYLES;
    soundPlay(SND_CLICK);
  } else if (in.touch == TE_HOLD) {
    showSec = !showSec;
    soundPlay(showSec ? SND_ON : SND_OFF);
    uiToast(showSec ? "Detik: ON" : "Detik: OFF");
  }
}

// ujung jarum; sudut dari arah jam 12, searah jarum jam
static void tip(int cx, int cy, float ang, float len, int& x, int& y) {
  x = cx + (int)roundf(len * sinf(ang));
  y = cy - (int)roundf(len * cosf(ang));
}

static void taperedHand(int cx, int cy, float ang, float len, float halfW) {
  int x, y;
  tip(cx, cy, ang, len, x, y);
  int bx1 = cx + (int)roundf(halfW * cosf(ang)), by1 = cy + (int)roundf(halfW * sinf(ang));
  int bx2 = cx - (int)roundf(halfW * cosf(ang)), by2 = cy - (int)roundf(halfW * sinf(ang));
  oled.fillTriangle(bx1, by1, bx2, by2, x, y, W);
  oled.drawLine(cx, cy, x, y, W);
}

static void dial(int cx, int cy, int r, bool numerals) {
  oled.drawCircle(cx, cy, r, W);
  for (int i = 0; i < 12; i++) {
    float a = i * (TWO_PI_F / 12.0f);
    int len = (i % 3 == 0) ? 5 : 3;
    int x1, y1, x2, y2;
    tip(cx, cy, a, r - 1, x1, y1);
    tip(cx, cy, a, r - 1 - len, x2, y2);
    oled.drawLine(x1, y1, x2, y2, W);
  }
  if (numerals) {
    oled.setTextSize(1);
    oled.setTextColor(W);
    oled.setCursor(cx - 6, cy - r + 8);  oled.print("12");
    oled.setCursor(cx - 2, cy + r - 15); oled.print("6");
    oled.setCursor(cx + r - 14, cy - 3); oled.print("3");
    oled.setCursor(cx - r + 9, cy - 3);  oled.print("9");
  }
}

static void hands(int cx, int cy, int r, const struct tm& t, bool valid) {
  int h = valid ? t.tm_hour : 10, m = valid ? t.tm_min : 10, s = valid ? t.tm_sec : 0;
  float aS = s * (TWO_PI_F / 60.0f);
  float aM = (m + s / 60.0f) * (TWO_PI_F / 60.0f);
  float aH = ((h % 12) + m / 60.0f) * (TWO_PI_F / 12.0f);

  taperedHand(cx, cy, aH, r * 0.50f, 2.5f);
  taperedHand(cx, cy, aM, r * 0.78f, 1.6f);
  if (showSec && valid) {
    int x, y, tx, ty;
    tip(cx, cy, aS, r * 0.88f, x, y);
    tip(cx, cy, aS + 3.14159f, 5, tx, ty);
    oled.drawLine(tx, ty, x, y, W);
  }
  oled.fillCircle(cx, cy, 2, W);
  oled.drawPixel(cx, cy, B);
}

static void draw() {
  struct tm t;
  timeNow(t);
  bool valid = timeValid();
  char b[24];

  oled.clearDisplay();
  oled.setTextColor(W);

  if (style == 0) {
    dial(64, 32, 31, false);
    hands(64, 32, 31, t, valid);
    oled.setTextSize(2);
    snprintf(b, sizeof(b), valid ? "%02d" : "--", t.tm_mday);
    oled.setCursor(5, 14); oled.print(b);
    oled.setTextSize(1);
    oled.setCursor(5, 33); oled.print(valid ? monthShort(t.tm_mon) : "---");
    oled.setTextSize(1);
    oled.setCursor(99, 16); oled.print(valid ? dayShort(t.tm_wday) : "---");
    snprintf(b, sizeof(b), valid ? "%04d" : "----", t.tm_year + 1900);
    oled.setCursor(99, 28); oled.print(b);
  } else if (style == 1) {
    dial(32, 32, 30, false);
    hands(32, 32, 30, t, valid);
    snprintf(b, sizeof(b), valid ? "%02d:%02d" : "--:--", t.tm_hour, t.tm_min);
    oled.setTextSize(2);
    oled.setCursor(66, 8); oled.print(b);
    if (showSec && valid) {
      snprintf(b, sizeof(b), ":%02d", t.tm_sec);
      oled.setTextSize(1);
      oled.setCursor(108, 25); oled.print(b);
    }
    oled.setTextSize(1);
    if (valid) {
      snprintf(b, sizeof(b), "%s %02d %s", dayShort(t.tm_wday), t.tm_mday, monthShort(t.tm_mon));
      oled.setCursor(66, 42); oled.print(b);
      snprintf(b, sizeof(b), "%04d", t.tm_year + 1900);
      oled.setCursor(66, 53); oled.print(b);
    }
  } else {
    dial(64, 32, 31, true);
    hands(64, 32, 31, t, valid);
  }
}

static bool busy() { return false; }

const Screen screenAnalog = {"JAM ANALOG", enter, update, draw, 200, busy};
```

</details>

<details>
<summary><code>src/screen_weather.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

// LAYAR 4 - Jam + cuaca (tata letak seperti foto referensi)
//  sentuh 1x : perbarui jam & cuaca lewat WiFi   |   sentuh 2x : detail

static bool detail = false;

static void enter() { detail = false; }

static void showBusy(const char* l1, const char* l2) {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  uiTextCenter(l1, 64, 18, 2);
  uiTextCenter(l2, 64, 44, 1);
  oled.display();
}

static void update(uint32_t, const InputState& in) {
  if (in.touch == TE_TAP1) {
    soundPlay(SND_CLICK);
    if (cfg.ssid.length() == 0) { uiToast("WiFi belum diatur", 1500); return; }
    showBusy("Memuat", "WiFi + cuaca...");
    const char* err = "";
    bool ok = netRefresh(true, &err);
    inputReset();
    if (ok) { soundPlay(SND_DONE); uiToast("Cuaca diperbarui", 1200); }
    else { soundPlay(SND_FAIL); uiToast(err[0] ? err : "Gagal", 1800); }
  } else if (in.touch == TE_TAP2) {
    detail = !detail;
    soundPlay(SND_CLICK);
  }
}

static void printTemp(int x, int y, bool withText) {
  oled.setTextSize(1);
  oled.setCursor(x, y);
  oled.print((int)roundf(tempShown(weather.temp)));
  int cx = oled.getCursorX();
  uiDegree(cx, y);
  oled.setCursor(cx + 5, y);
  oled.print(cfg.fahrenheit ? "F" : "C");
  if (withText) { oled.print(" "); oled.print(weatherText(weather.code)); }
}

static void drawMain(const struct tm& t, bool valid) {
  char b[24];
  int hh = t.tm_hour % 12;
  if (hh == 0) hh = 12;

  // jam besar 12 jam + AM/PM + detik (seperti foto)
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(3);
  oled.setCursor(2, 4);
  if (valid) snprintf(b, sizeof(b), "%02d:%02d", hh, t.tm_min);
  else snprintf(b, sizeof(b), "--:--");
  oled.print(b);

  oled.setTextSize(1);
  oled.setCursor(98, 5);
  oled.print(valid ? (t.tm_hour >= 12 ? "PM" : "AM") : "--");
  oled.setTextSize(2);
  oled.setCursor(98, 12);
  if (valid) { snprintf(b, sizeof(b), "%02d", t.tm_sec); oled.print(b); }
  else oled.print("--");

  oled.drawFastHLine(0, 29, 128, SSD1306_WHITE);

  // ikon cuaca di kanan bawah garis
  if (weather.valid) uiWeatherIcon(108, 33, weatherIcon(weather.code));

  // tanggal & cuaca
  oled.setTextSize(1);
  oled.setCursor(2, 35);
  if (valid) {
    snprintf(b, sizeof(b), "%s %02d %s", dayShort(t.tm_wday), t.tm_mday, monthShort(t.tm_mon));
    oled.print(b);
  } else oled.print("Jam belum diatur");

  if (weather.valid) printTemp(2, 46, true);
  else { oled.setCursor(2, 46); oled.print("Sentuh: ambil cuaca"); }

  oled.setCursor(2, 56);
  if (weather.valid) {
    time_t e = weather.fetched;
    struct tm tf;
    localtime_r(&e, &tf);
    snprintf(b, sizeof(b), "update %02d:%02d", tf.tm_hour, tf.tm_min);
    oled.print(b);
  } else oled.print(cfg.ssid.length() ? "belum diperbarui" : "atur WiFi di web");
}

static void drawDetail() {
  oled.setTextColor(SSD1306_WHITE);
  if (!weather.valid) {
    uiTextCenter("Belum ada data", 64, 18, 1);
    uiTextCenter("Sentuh 1x untuk ambil", 64, 32, 1);
    uiTextCenter("cuaca lewat WiFi", 64, 42, 1);
    return;
  }
  char b[24];
  oled.setTextSize(3);
  oled.setCursor(2, 4);
  int tv = (int)roundf(tempShown(weather.temp));
  snprintf(b, sizeof(b), "%d", tv);
  oled.print(b);
  int cx = oled.getCursorX();
  uiDegree(cx + 1, 6);
  oled.setCursor(cx + 6, 4);
  oled.print(cfg.fahrenheit ? "F" : "C");
  uiWeatherIcon(104, 6, weatherIcon(weather.code));

  oled.drawFastHLine(0, 29, 128, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(2, 33); oled.print(weatherText(weather.code));
  snprintf(b, sizeof(b), "Lembap %d%%", weather.hum);
  oled.setCursor(2, 43); oled.print(b);
  snprintf(b, sizeof(b), "Angin %d km/j", (int)roundf(weather.wind));
  oled.setCursor(2, 53); oled.print(b);
}

static void draw() {
  struct tm t;
  timeNow(t);
  oled.clearDisplay();
  if (detail) drawDetail();
  else drawMain(t, timeValid());
}

static bool busy() { return false; }

const Screen screenWeather = {"CUACA", enter, update, draw, 250, busy};
```

</details>

<details>
<summary><code>src/screen_eyes.cpp</code></summary>

```cpp
#include "app.h"
#include <math.h>

// LAYAR 5 - Mata robot
//  sentuh 1x bingung | 2x kaget | 3x marah | 4x jatuh cinta | tahan = senang
//  diam saja: berkedip & melirik acak; 25 detik tanpa sentuhan: ngantuk

static const uint16_t CW = SSD1306_WHITE, CB = SSD1306_BLACK;

enum Mood : uint8_t { M_NORMAL, M_CONFUSED, M_SURPRISED, M_ANGRY, M_LOVE, M_HAPPY, M_SLEEPY };

struct Eye { float w, hl, hr, r, gap, angry, happy, pupil; };

static Mood mood = M_NORMAL;
static Eye cur = {34, 38, 38, 10, 14, 0, 0, 0};
static Eye tgt = cur;
static uint32_t moodStart = 0, moodUntil = 0, lastInteract = 0;
static uint32_t nextBlink = 0, blinkStart = 0, nextGaze = 0, lastStep = 0;
static float gazeX = 0, gazeY = 0, gazeTX = 0, gazeTY = 0;

static void setMood(Mood m, uint32_t durMs) {
  mood = m;
  moodStart = millis();
  moodUntil = durMs ? moodStart + durMs : 0;
  lastInteract = moodStart;
}

static void enter() {
  mood = M_NORMAL;
  moodUntil = 0;
  lastInteract = millis();
  nextBlink = lastInteract + 1800;
  nextGaze = lastInteract + 1200;
  cur = tgt = Eye{34, 38, 38, 10, 14, 0, 0, 0};
}

static void approach(float& v, float t, float k) { v += (t - v) * k; }

static void animate(uint32_t now) {
  switch (mood) {
    case M_NORMAL:    tgt = Eye{34, 38, 38, 10, 14, 0, 0, 0}; break;
    case M_CONFUSED:  tgt = Eye{34, 26, 42, 10, 12, 0, 0, 0}; break;
    case M_SURPRISED: tgt = Eye{40, 46, 46, 20, 10, 0, 0, 5}; break;
    case M_ANGRY:     tgt = Eye{36, 34, 34, 8, 12, 1, 0, 0}; break;
    case M_LOVE:      tgt = Eye{34, 34, 34, 10, 14, 0, 0, 0}; break;
    case M_HAPPY:     tgt = Eye{36, 34, 34, 16, 12, 0, 1, 0}; break;
    case M_SLEEPY:    tgt = Eye{36, 10, 10, 5, 14, 0, 0, 0}; break;
  }
  approach(cur.w, tgt.w, 0.3f);   approach(cur.hl, tgt.hl, 0.3f);
  approach(cur.hr, tgt.hr, 0.3f); approach(cur.r, tgt.r, 0.3f);
  approach(cur.gap, tgt.gap, 0.3f);
  approach(cur.angry, tgt.angry, 0.3f); approach(cur.happy, tgt.happy, 0.3f);
  approach(cur.pupil, tgt.pupil, 0.3f);

  if (mood == M_NORMAL && now >= nextGaze) {          // lirik acak
    gazeTX = (float)random(-12, 13);
    gazeTY = (float)random(-6, 7);
    nextGaze = now + random(1200, 3500);
  }
  if (mood != M_NORMAL) { gazeTX = 0; gazeTY = 0; }
  approach(gazeX, gazeTX, 0.25f);
  approach(gazeY, gazeTY, 0.25f);

  if (now >= nextBlink) {                              // kedip acak
    blinkStart = now;
    nextBlink = now + random(2200, 5500);
  }
}

static void update(uint32_t now, const InputState& in) {
  if (in.touchEdge && mood == M_SLEEPY) setMood(M_NORMAL, 0);
  if (in.touch != TE_NONE || in.touchEdge) lastInteract = now;

  switch (in.touch) {
    case TE_TAP1: setMood(M_CONFUSED, 2400); soundPlay(SND_CLICK); break;
    case TE_TAP2: setMood(M_SURPRISED, 1800); soundPlay(SND_SURPRISE); break;
    case TE_TAP3: setMood(M_ANGRY, 2400); soundTone(300, 120); break;
    case TE_TAP4: setMood(M_LOVE, 3200); soundPlay(SND_SAVE); break;
    case TE_HOLD: setMood(M_HAPPY, 2800); soundPlay(SND_HAPPY); break;
    default: break;
  }

  if (moodUntil && now > moodUntil) { mood = M_NORMAL; moodUntil = 0; }
  if (mood == M_NORMAL && now - lastInteract > 25000UL) mood = M_SLEEPY;

  if (now - lastStep >= 33) {
    lastStep = now;
    animate(now);
  }
}

static void drawEyes() {
  uint32_t now = millis();

  // kedip: tutup cepat, buka agak lambat
  float bf = 1.0f;
  uint32_t bt = now - blinkStart;
  if (bt < 170 && mood != M_LOVE && mood != M_SLEEPY) {
    bf = bt < 70 ? 1.0f - 0.9f * (bt / 70.0f) : 0.1f + 0.9f * ((bt - 70) / 100.0f);
  }

  float jit = 0;
  if (mood == M_CONFUSED && now - moodStart < 1500) jit = sinf((now - moodStart) * 0.03f) * 5.0f;
  if (mood == M_ANGRY) jit = sinf(now * 0.09f) * 1.3f;

  float w = cur.w, gap = cur.gap;
  float hL = cur.hl * bf, hR = cur.hr * bf;
  float xl = (128.0f - (2 * w + gap)) / 2.0f + gazeX + jit;
  float xr = xl + w + gap;
  float yl = 32.0f - hL / 2.0f + gazeY;
  float yr = 32.0f - hR / 2.0f + gazeY;
  int r = (int)cur.r;

  if (mood == M_LOVE) {                                // mata hati yang berdenyut
    float p = 1.0f + 0.18f * sinf(now * 0.012f);
    int hr_ = (int)(8 * p);
    uiHeart(40, 28, hr_, true);
    uiHeart(88, 28, hr_, true);
    return;
  }

  oled.fillRoundRect((int)xl, (int)yl, (int)w, (int)hL, r, CW);
  oled.fillRoundRect((int)xr, (int)yr, (int)w, (int)hR, r, CW);

  if (cur.pupil > 0.5f) {                              // kaget: bola mata kecil
    oled.fillCircle((int)(xl + w / 2 + gazeX * 0.2f), (int)(yl + hL / 2), (int)cur.pupil, CB);
    oled.fillCircle((int)(xr + w / 2 + gazeX * 0.2f), (int)(yr + hR / 2), (int)cur.pupil, CB);
  }
  if (cur.angry > 0.05f) {                             // kelopak miring ke tengah
    int a = (int)(cur.angry * hL * 0.55f);
    oled.fillTriangle((int)xl - 1, (int)yl - 1, (int)(xl + w) + 1, (int)yl - 1, (int)(xl + w) + 1, (int)yl + a, CB);
    oled.fillTriangle((int)xr - 1, (int)yr - 1, (int)(xr + w) + 1, (int)yr - 1, (int)xr - 1, (int)yr + a, CB);
  }
  if (cur.happy > 0.05f) {                             // kelopak bawah naik: mata tersenyum
    int cut = (int)(cur.happy * hL * 0.55f);
    oled.fillRoundRect((int)xl - 1, (int)(yl + hL) - cut, (int)w + 2, (int)hL, r, CB);
    oled.fillRoundRect((int)xr - 1, (int)(yr + hR) - cut, (int)w + 2, (int)hR, r, CB);
  }
}

static void draw() {
  oled.clearDisplay();
  drawEyes();
  oled.setTextColor(CW);

  uint32_t now = millis();
  if (mood == M_CONFUSED) {
    oled.setTextSize(2);
    oled.setCursor(112, 0);
    oled.print("?");
  } else if (mood == M_SURPRISED) {
    oled.setTextSize(2);
    oled.setCursor(114, 0);
    oled.print("!");
  } else if (mood == M_SLEEPY) {
    int ph = (now / 600) % 3;
    oled.setTextSize(1);
    oled.setCursor(96, 8);  oled.print("z");
    if (ph >= 1) { oled.setTextSize(1); oled.setCursor(104, 3); oled.print("z"); }
    if (ph >= 2) { oled.setTextSize(2); oled.setCursor(112, 0); oled.print("Z"); }
  }
}

static bool busy() { return false; }

const Screen screenEyes = {"MATA ROBOT", enter, update, draw, 33, busy};
```

</details>

<details>
<summary><code>src/screen_game.cpp</code></summary>

```cpp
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
```

</details>

<details>
<summary><code>tools/embed_web.py</code></summary>

```python
# Dijalankan otomatis oleh PlatformIO sebelum build.
# web/index.html  ->  include/webpage.h  (disimpan di flash sebagai PROGMEM)
import os
Import("env")  # noqa: F821  (disediakan PlatformIO)

root = env.subst("$PROJECT_DIR")  # noqa: F821
src = os.path.join(root, "web", "index.html")
dst = os.path.join(root, "include", "webpage.h")

with open(src, encoding="utf-8") as f:
    html = f.read()
if ')KALA"' in html:
    raise SystemExit("index.html tidak boleh mengandung teks: )KALA\"")

out = ('#pragma once\n#include <pgmspace.h>\n\n'
       '// FILE OTOMATIS dari web/index.html, jangan diedit manual.\n'
       'const char PAGE[] PROGMEM = R"KALA(' + html + ')KALA";\n')

old = open(dst, encoding="utf-8").read() if os.path.exists(dst) else ""
if old != out:
    with open(dst, "w", encoding="utf-8") as f:
        f.write(out)
    print("embed_web: webpage.h diperbarui (%d byte)" % len(html.encode()))
```

</details>

<details>
<summary><code>web/index.html</code></summary>

```html
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="color-scheme" content="dark">
<title>Kalaprana</title>
<style>
:root{--bg:#0e1014;--card:#171a21;--card2:#1d2129;--line:#272c36;--text:#e8eaed;--muted:#8b93a1;--accent:#4cc9a6;--ink:#06261d;--warn:#ffb454;--bad:#ff6b6b}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:var(--bg);color:var(--text);font:16px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif}
.wrap{max-width:460px;margin:0 auto;padding:18px 16px 96px}
header{display:flex;align-items:center;justify-content:space-between;gap:10px}
.brand{display:flex;align-items:center;gap:10px}
h1{font-size:22px;margin:0;letter-spacing:.3px}
.sub{color:var(--muted);font-size:13px;margin:2px 0 14px}
.badge{font-size:12px;padding:4px 10px;border-radius:99px;border:1px solid var(--line);color:var(--muted);white-space:nowrap}
.badge.on{color:var(--accent);border-color:var(--accent)}
.badge.demo{color:var(--warn);border-color:var(--warn)}
.note{display:none;font-size:13px;color:var(--warn);background:#2a2216;border:1px solid #4a3a1c;border-radius:10px;padding:10px 12px;margin-bottom:12px}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:16px;margin-bottom:14px}
.card h2{font-size:12px;font-weight:600;color:var(--muted);text-transform:uppercase;letter-spacing:.8px;margin:0 0 12px}
.row{display:flex;justify-content:space-between;align-items:baseline;gap:12px}
.lbl{color:var(--muted);font-size:14px}
.big{font-size:30px;font-weight:600;font-variant-numeric:tabular-nums}
.big.dev{color:var(--accent)}
.hint{color:var(--muted);font-size:13px;margin-top:8px}
.tiles{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.tile{background:var(--card2);border-radius:10px;padding:10px 12px}
.tile b{display:block;font-size:20px;font-weight:600;font-variant-numeric:tabular-nums}
.tile span{font-size:12px;color:var(--muted)}
.bar{height:5px;border-radius:3px;background:#2b303a;margin-top:6px;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--accent);transition:width .4s}
button{width:100%;padding:13px;border:0;border-radius:10px;font-family:inherit;font-size:16px;font-weight:600;background:var(--accent);color:var(--ink);margin-top:14px;cursor:pointer}
button.alt{background:var(--card2);color:var(--text);border:1px solid var(--line)}
button.danger{background:#2a1a1c;color:var(--bad);border:1px solid #4a2428}
button:active{transform:scale(.98)}
button:disabled{opacity:.5}
.two{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.two button{margin-top:10px}
label.f{display:block;font-size:13px;color:var(--muted);margin-top:12px}
input[type=time],input[type=text],input[type=password],input[type=number],select{width:100%;padding:12px;margin-top:6px;border-radius:10px;border:1px solid var(--line);background:#11141a;color:var(--text);font-family:inherit;font-size:16px}
select{appearance:none;-webkit-appearance:none}
input:focus,select:focus,button:focus-visible{outline:2px solid var(--accent);outline-offset:1px}
input[type=range]{width:100%;margin:10px 0 0;accent-color:var(--accent)}
.switch{position:relative;display:flex;align-items:center;justify-content:space-between;gap:12px;margin-top:14px;cursor:pointer}
.switch input{position:absolute;opacity:0;width:0;height:0}
.track{flex:none;width:46px;height:26px;border-radius:99px;background:#2b303a;position:relative;transition:background .2s}
.track::after{content:"";position:absolute;top:3px;left:3px;width:20px;height:20px;border-radius:50%;background:#fff;transition:transform .2s}
.switch input:checked+.track{background:var(--accent)}
.switch input:checked+.track::after{transform:translateX(20px)}
.switch input:focus-visible+.track{outline:2px solid var(--accent);outline-offset:2px}
.check{display:flex;align-items:center;gap:8px;margin-top:10px;font-size:14px;color:var(--muted)}
table{width:100%;border-collapse:collapse;font-size:14px}
td{padding:7px 0;border-top:1px solid var(--line);vertical-align:top}
td:first-child{color:var(--muted);width:42%;padding-right:8px}
.sec{font-size:13px;color:var(--accent);margin:14px 0 2px;font-weight:600}
#toast{position:fixed;left:16px;right:16px;bottom:20px;max-width:428px;margin:0 auto;padding:12px 14px;border-radius:10px;font-size:15px;opacity:0;transform:translateY(12px);pointer-events:none;transition:all .25s;background:#222833;border:1px solid var(--line);z-index:9}
#toast.show{opacity:1;transform:none}
#toast.ok{border-color:var(--accent);color:var(--accent)}
#toast.bad{border-color:var(--bad);color:var(--bad)}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div class="brand">
      <svg width="44" height="22" viewBox="0 0 44 22" aria-hidden="true"><polyline points="0,12 10,12 14,3 19,20 24,8 28,12 44,12" fill="none" stroke="#4cc9a6" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/></svg>
      <h1>Kalaprana</h1>
    </div>
    <span class="badge" id="badge">Menghubungkan</span>
  </header>
  <p class="sub">waktu &amp; denyut</p>
  <div class="note" id="demoNote">Mode demo: halaman ini belum tersambung ke jam, datanya hanya contoh.</div>

  <section class="card">
    <h2>Jam</h2>
    <div class="row"><span class="lbl">Jam HP</span><span class="big" id="phone">--:--:--</span></div>
    <div class="row" style="margin-top:6px"><span class="lbl">Jam Kalaprana</span><span class="big dev" id="dev">--:--:--</span></div>
    <div class="hint" id="diff">Menghubungkan ke jam...</div>
    <label class="check"><input type="checkbox" id="followTz" checked> Ikuti zona waktu HP saat sinkron</label>
    <button id="bSync">Sinkron sekarang</button>
  </section>

  <section class="card">
    <h2>Status jam</h2>
    <div class="tiles">
      <div class="tile"><span>Baterai</span><b id="tBat">--</b><div class="bar"><i id="tBatBar"></i></div></div>
      <div class="tile"><span>BPM terakhir</span><b id="tBpm">--</b></div>
      <div class="tile"><span>Cuaca</span><b id="tWx">--</b></div>
      <div class="tile"><span>Skor game</span><b id="tHs">--</b></div>
    </div>
    <div class="hint" id="wxAge"></div>
  </section>

  <section class="card">
    <h2>Alarm</h2>
    <input type="time" id="at" value="07:00" aria-label="Jam alarm">
    <label class="switch"><span>Alarm aktif</span><input type="checkbox" id="aon"><span class="track"></span></label>
    <div class="hint">Di jam: layar 1, tahan sentuhan untuk menyalakan/mematikan alarm.</div>
    <button id="bAlarm">Simpan alarm</button>
  </section>

  <section class="card">
    <h2>Tampilan &amp; suara</h2>
    <label class="f" for="br">Kecerahan layar: <b id="brV">50%</b></label>
    <input type="range" id="br" min="1" max="255" value="128">
    <label class="f" for="to">Layar mati setelah: <b id="toV">15 detik</b></label>
    <input type="range" id="to" min="5" max="120" step="5" value="15">
    <label class="switch"><span>Suara buzzer</span><input type="checkbox" id="snd" checked><span class="track"></span></label>
    <label class="switch"><span>Jam 24 jam (layar 1)</span><input type="checkbox" id="h24" checked><span class="track"></span></label>
    <label class="switch"><span>Suhu dalam Fahrenheit</span><input type="checkbox" id="fh"><span class="track"></span></label>
    <button id="bDisp">Simpan tampilan</button>
  </section>

  <section class="card">
    <h2>Zona waktu &amp; lokasi cuaca</h2>
    <label class="f" for="tz">Zona waktu</label>
    <select id="tz"></select>
    <label class="f" for="city">Kota (isi otomatis koordinat)</label>
    <select id="city"></select>
    <div class="two">
      <div><label class="f" for="lat">Lintang</label><input type="number" id="lat" step="0.0001" inputmode="decimal"></div>
      <div><label class="f" for="lon">Bujur</label><input type="number" id="lon" step="0.0001" inputmode="decimal"></div>
    </div>
    <button class="alt" id="bGeo">Pakai lokasi HP</button>
    <div class="hint">Koordinat dipakai layar 4 untuk mengambil cuaca dari Open-Meteo (butuh WiFi rumah).</div>
    <button id="bLoc">Simpan zona &amp; lokasi</button>
  </section>

  <section class="card">
    <h2>WiFi rumah (sinkron otomatis &amp; cuaca)</h2>
    <label class="f" for="ss">Nama WiFi</label>
    <input type="text" id="ss" placeholder="Nama WiFi" autocomplete="off" autocapitalize="off">
    <label class="f" for="pw">Password</label>
    <input type="password" id="pw" placeholder="Password" autocomplete="off">
    <label class="check"><input type="checkbox" id="show"> Tampilkan password</label>
    <div class="hint">WiFi harus 2,4 GHz. Kosongkan nama lalu simpan untuk menghapus.</div>
    <button id="bWifi">Simpan WiFi</button>
  </section>

  <section class="card">
    <h2>Kontrol di jam</h2>
    <table>
      <tr><td>Tombol kiri (pin 3)</td><td>Layar sebelumnya. Tahan: kembali ke layar 1</td></tr>
      <tr><td>Tombol kanan (pin 10)</td><td>Layar berikutnya. Tahan 2 detik: web setup ini</td></tr>
      <tr><td>Sentuh</td><td>Aksi layar yang sedang tampil</td></tr>
    </table>
    <div class="sec">1. Beranda</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Ganti info bawah (cuaca, BPM, baterai, WiFi)</td></tr>
      <tr><td>Tahan</td><td>Alarm nyala / mati</td></tr>
    </table>
    <div class="sec">2. Detak jantung</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Mulai / batalkan pengukuran</td></tr>
      <tr><td>Sentuh 2x</td><td>Riwayat hasil</td></tr>
    </table>
    <div class="sec">3. Jam analog</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Ganti gaya jam</td></tr>
      <tr><td>Tahan</td><td>Jarum detik nyala / mati</td></tr>
    </table>
    <div class="sec">4. Cuaca</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Perbarui jam &amp; cuaca lewat WiFi</td></tr>
      <tr><td>Sentuh 2x</td><td>Detail (lembap, angin)</td></tr>
    </table>
    <div class="sec">5. Mata robot</div>
    <table>
      <tr><td>Sentuh 1x</td><td>Bingung</td></tr>
      <tr><td>Sentuh 2x</td><td>Kaget</td></tr>
      <tr><td>Sentuh 3x</td><td>Marah</td></tr>
      <tr><td>Sentuh 4x</td><td>Jatuh cinta</td></tr>
      <tr><td>Tahan</td><td>Senang</td></tr>
    </table>
    <div class="sec">6. Game dino</div>
    <table>
      <tr><td>Sentuh</td><td>Lompat (tahan = lompat lebih tinggi), ulang saat game over</td></tr>
    </table>
  </section>

  <section class="card">
    <h2>Sistem</h2>
    <div class="two">
      <button class="alt" id="bBeep">Tes bunyi</button>
      <button class="alt" id="bBpm">Hapus BPM</button>
      <button class="alt" id="bHs">Reset skor game</button>
      <button class="danger" id="bBoot">Restart jam</button>
    </div>
    <div class="hint" id="fw"></div>
  </section>
</div>
<div id="toast" role="status" aria-live="polite"></div>

<script>
(function(){
'use strict';
var DEMO = !/^192\.168\.4\.1$/.test(location.hostname) && location.search.indexOf('live') < 0;

function $(id){ return document.getElementById(id); }
function p2(n){ return (n < 10 ? '0' : '') + n; }
function fmt(s){ s = ((s % 86400) + 86400) % 86400; return p2(Math.floor(s / 3600)) + ':' + p2(Math.floor((s % 3600) / 60)) + ':' + p2(s % 60); }
function human(s){ s = Math.abs(s); if (s < 60) return s + ' detik'; var m = Math.floor(s / 60); if (m < 60) return m + ' menit ' + (s % 60) + ' detik'; return Math.floor(m / 60) + ' jam ' + (m % 60) + ' menit'; }
function tzName(m){ var a = Math.abs(m), h = Math.floor(a / 60), mm = a % 60; return 'UTC' + (m < 0 ? '-' : '+') + h + (mm ? ':' + p2(mm) : ''); }

var WX = {0:'Cerah',1:'Dominan cerah',2:'Berawan sebagian',3:'Mendung',45:'Berkabut',48:'Berkabut',51:'Gerimis',53:'Gerimis',55:'Gerimis',56:'Gerimis',57:'Gerimis',61:'Hujan',63:'Hujan',65:'Hujan lebat',66:'Hujan lebat',67:'Hujan lebat',71:'Salju',73:'Salju',75:'Salju',77:'Salju',80:'Hujan sesaat',81:'Hujan sesaat',82:'Hujan deras',85:'Salju sesaat',86:'Salju sesaat',95:'Badai petir',96:'Badai & es',99:'Badai & es'};

var TZS = [[-480,'Pasifik AS'],[-300,'Timur AS'],[0,'London'],[60,'Eropa tengah'],[120,'Eropa timur'],[180,'Moskow'],[330,'India'],[420,'WIB, Bangkok'],[480,'WITA, Singapura'],[540,'WIT, Tokyo'],[600,'Sydney'],[720,'Selandia Baru']];
var CITIES = [['Pilih kota...',null,null],['Jakarta',-6.2088,106.8456],['Bandung',-6.9175,107.6191],['Semarang',-6.9667,110.4167],['Yogyakarta',-7.7956,110.3695],['Surabaya',-7.2575,112.7521],['Denpasar',-8.6705,115.2126],['Medan',3.5952,98.6722],['Palembang',-2.9761,104.7754],['Pontianak',-0.0263,109.3425],['Balikpapan',-1.2379,116.8529],['Makassar',-5.1477,119.4327],['Jayapura',-2.5337,140.7181],['Bangkok',13.7563,100.5018]];

/* ---------- jam palsu untuk mode demo ---------- */
var demo = { off: -754000, ah: 7, am: 0, aon: 0, ssid: '', tz: 420, lat: -6.2088, lon: 106.8456, br: 128, to: 15, snd: 1, h24: 1, f: 0, hs: 87, bpm: 72, bat: 76 };
function demoApi(path){
  var u = new URL(path, 'http://demo.local'), q = u.searchParams, r = { ok: true, msg: 'OK' };
  var p = u.pathname;
  if (p === '/status'){
    var d = new Date(Date.now() + demo.off);
    r = { valid: 1, epoch: Math.floor((Date.now() + demo.off) / 1000), h: d.getHours(), m: d.getMinutes(), s: d.getSeconds(), tz: demo.tz, ah: demo.ah, am: demo.am, aon: demo.aon, ssid: demo.ssid, bat: demo.bat, bv: 3.91, bpm: demo.bpm, wt: 28.4, wc: 2, wage: 420, lat: demo.lat, lon: demo.lon, br: demo.br, to: demo.to, snd: demo.snd, h24: demo.h24, f: demo.f, hs: demo.hs, fw: '1.0.0 (demo)' };
  } else if (p === '/set'){ demo.off = 0; if (q.get('tz')) demo.tz = +q.get('tz'); r.msg = 'Jam disinkronkan';
  } else if (p === '/alarm'){ demo.ah = +q.get('h'); demo.am = +q.get('m'); demo.aon = +q.get('on'); r.msg = demo.aon ? 'Alarm aktif ' + p2(demo.ah) + ':' + p2(demo.am) : 'Alarm dimatikan';
  } else if (p === '/wifi'){ demo.ssid = q.get('ssid') || ''; r.msg = demo.ssid ? 'WiFi tersimpan' : 'WiFi dihapus';
  } else if (p === '/cfg'){ ['tz','lat','lon','br','to','snd','h24','f'].forEach(function(k){ if (q.has(k)) demo[k] = +q.get(k); }); r.msg = 'Pengaturan tersimpan';
  } else if (p === '/act'){ var a = q.get('do'); if (a === 'reseths') demo.hs = 0; if (a === 'clearbpm') demo.bpm = 0; r.msg = {beep:'Bip',reseths:'Skor game direset',clearbpm:'Riwayat BPM dihapus',reboot:'Jam restart...'}[a] || 'OK';
  }
  return new Promise(function(res){ setTimeout(function(){ res(r); }, 220); });
}
function api(path){
  if (DEMO) return demoApi(path);
  return fetch(path, { cache: 'no-store' }).then(function(r){ return r.json(); });
}

/* ---------- tampilan ---------- */
var tt;
function toast(msg, ok){ var t = $('toast'); t.textContent = msg; t.className = 'show ' + (ok ? 'ok' : 'bad'); clearTimeout(tt); tt = setTimeout(function(){ t.className = ''; }, 3000); }
function badge(s){ var b = $('badge'); if (s === 'on'){ b.textContent = 'Terhubung'; b.className = 'badge on'; } else if (s === 'demo'){ b.textContent = 'Mode demo'; b.className = 'badge demo'; } else { b.textContent = 'Terputus'; b.className = 'badge'; } }
function fail(){ toast('Gagal mengirim ke jam', false); }
function done(r){ toast(r.msg, r.ok); return r; }

var dev = null, loaded = false, autoDone = false, fails = 0;

function tick(){
  var d = new Date();
  $('phone').textContent = p2(d.getHours()) + ':' + p2(d.getMinutes()) + ':' + p2(d.getSeconds());
  $('dev').textContent = (dev && dev.valid) ? fmt(dev.sec + Math.floor((performance.now() - dev.at) / 1000)) : '--:--:--';
}

function fillForm(r){
  $('at').value = p2(r.ah) + ':' + p2(r.am);
  $('aon').checked = !!r.aon;
  $('br').value = r.br; $('to').value = r.to;
  $('snd').checked = !!r.snd; $('h24').checked = !!r.h24; $('fh').checked = !!r.f;
  $('lat').value = r.lat; $('lon').value = r.lon;
  $('ss').value = r.ssid || '';
  var sel = $('tz'), has = false, i;
  for (i = 0; i < sel.options.length; i++) if (+sel.options[i].value === r.tz) has = true;
  if (!has){ var o = document.createElement('option'); o.value = r.tz; o.textContent = tzName(r.tz); sel.appendChild(o); }
  sel.value = r.tz;
  sliders();
}

function refresh(){
  return api('/status').then(function(r){
    fails = 0;
    badge(DEMO ? 'demo' : 'on');
    dev = { valid: !!r.valid, sec: r.h * 3600 + r.m * 60 + r.s, at: performance.now() };
    if (r.valid){
      var df = Math.round(r.epoch - Date.now() / 1000);
      $('diff').textContent = (Math.abs(df) <= 1 ? 'Sudah pas' : 'Beda ' + human(df) + ', tekan sinkron') + '  (' + tzName(r.tz) + ')';
    } else { $('diff').textContent = 'Jam belum pernah diatur, tekan sinkron'; }
    $('tBat').textContent = r.bat >= 0 ? r.bat + '%' : '--';
    $('tBatBar').style.width = (r.bat >= 0 ? r.bat : 0) + '%';
    $('tBpm').textContent = r.bpm > 0 ? r.bpm : '--';
    $('tWx').textContent = r.wage >= 0 ? Math.round(r.f ? r.wt * 1.8 + 32 : r.wt) + (r.f ? 'F ' : 'C ') + (WX[r.wc] || '') : '--';
    $('tHs').textContent = r.hs;
    $('wxAge').textContent = r.wage >= 0 ? 'Cuaca diperbarui ' + human(r.wage) + ' lalu' : (r.bat < 0 ? 'Baterai: divider belum terpasang' : 'Cuaca belum diambil (layar 4, sentuh)');
    $('fw').textContent = 'Firmware ' + r.fw + (r.bat >= 0 ? '  |  ' + r.bv + ' V' : '');
    if (!loaded){ loaded = true; fillForm(r); }
    if (!DEMO && !autoDone){ autoDone = true; syncNow(true); }
  }).catch(function(){
    fails++; badge('off');
    $('diff').textContent = 'Tidak tersambung ke jam';
    if (fails === 2) toast('Tidak tersambung. Cek WiFi Kalaprana.', false);
  });
}

function syncNow(auto){
  var b = $('bSync'); b.disabled = true;
  var url = '/set?ms=' + Date.now() + ($('followTz').checked ? '&tz=' + (-new Date().getTimezoneOffset()) : '');
  return api(url).then(function(r){ toast(auto && r.ok ? 'Jam otomatis disinkron' : r.msg, r.ok); return refresh(); }).catch(fail).then(function(){ b.disabled = false; });
}

function sliders(){
  $('brV').textContent = Math.round($('br').value / 2.55) + '%';
  $('toV').textContent = $('to').value + ' detik';
}

/* ---------- isi pilihan ---------- */
(function(){
  var tz = $('tz'), city = $('city');
  TZS.forEach(function(z){ var o = document.createElement('option'); o.value = z[0]; o.textContent = tzName(z[0]) + '  ' + z[1]; tz.appendChild(o); });
  CITIES.forEach(function(c, i){ var o = document.createElement('option'); o.value = i; o.textContent = c[0]; city.appendChild(o); });
  tz.value = 420;
})();

/* ---------- tombol ---------- */
$('bSync').onclick = function(){ syncNow(false); };
$('bAlarm').onclick = function(){
  var v = ($('at').value || '07:00').split(':');
  api('/alarm?h=' + (+v[0]) + '&m=' + (+v[1]) + '&on=' + ($('aon').checked ? 1 : 0)).then(done).then(refresh).catch(fail);
};
$('br').oninput = sliders; $('to').oninput = sliders;
$('bDisp').onclick = function(){
  api('/cfg?br=' + $('br').value + '&to=' + $('to').value + '&snd=' + ($('snd').checked ? 1 : 0) + '&h24=' + ($('h24').checked ? 1 : 0) + '&f=' + ($('fh').checked ? 1 : 0)).then(done).then(refresh).catch(fail);
};
$('city').onchange = function(){ var c = CITIES[+this.value]; if (c && c[1] !== null){ $('lat').value = c[1]; $('lon').value = c[2]; } };
$('bGeo').onclick = function(){
  if (!navigator.geolocation){ toast('Browser tidak mendukung lokasi', false); return; }
  navigator.geolocation.getCurrentPosition(function(p){ $('lat').value = p.coords.latitude.toFixed(4); $('lon').value = p.coords.longitude.toFixed(4); toast('Lokasi HP dipakai', true); },
    function(){ toast('Lokasi diblokir browser, pilih kota atau isi manual', false); }, { timeout: 8000 });
};
$('bLoc').onclick = function(){
  var lat = parseFloat($('lat').value), lon = parseFloat($('lon').value);
  if (isNaN(lat) || isNaN(lon)){ toast('Isi lintang dan bujur dulu', false); return; }
  api('/cfg?tz=' + $('tz').value + '&lat=' + lat + '&lon=' + lon).then(done).then(refresh).catch(fail);
};
$('bWifi').onclick = function(){
  api('/wifi?ssid=' + encodeURIComponent($('ss').value) + '&pass=' + encodeURIComponent($('pw').value)).then(done).catch(fail);
};
$('show').onchange = function(){ $('pw').type = this.checked ? 'text' : 'password'; };
function act(a){ return function(){ if ((a === 'reboot' || a === 'reseths' || a === 'clearbpm') && !confirm('Yakin?')) return; api('/act?do=' + a).then(done).then(refresh).catch(fail); }; }
$('bBeep').onclick = act('beep'); $('bBpm').onclick = act('clearbpm'); $('bHs').onclick = act('reseths'); $('bBoot').onclick = act('reboot');

/* ---------- mulai ---------- */
if (DEMO){ $('demoNote').style.display = 'block'; badge('demo'); }
tick(); setInterval(tick, 500);
refresh(); setInterval(refresh, 4000);
})();
</script>
</body>
</html>
```

</details>

## Lisensi

[isi lisensi, misalnya MIT]
