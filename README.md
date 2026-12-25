# Kalaprana

**Jam tangan digital DIY berbasis ESP32-C3 dengan pemantau detak jantung.**
*Kala* berarti waktu dan *prana* berarti napas atau denyut. Proyek tugas besar Research Group RnEST Lab, S1 Teknik Komputer, Telkom University.

<p align="center"><img src="assets/pcb-terpasang-atas.png" alt="Kalaprana terpasang" width="320"></p>

> Bukan alat medis. Nilai BPM dari MAX30102 hanya untuk hobi dan eksperimen.

## Fitur

- Enam tampilan di layar OLED 0,96": beranda, detak jantung, jam analog, jam dan cuaca, mata robot, dan game Dino.
- Dua tombol untuk pindah layar dan satu sensor sentuh untuk aksi di tiap layar.
- Pengukuran detak jantung dengan sensor MAX30102.
- Pengaturan jam, alarm, kecerahan, dan WiFi lewat halaman web di HP, tanpa mengunggah ulang firmware.
- Daya dari baterai LiPo 500 mAh dengan modul pengisi TP4056.

## Perangkat keras

| Komponen | Keterangan |
|---|---|
| Mikrokontroler | ESP32-C3 Super Mini |
| Layar | OLED SSD1306 0,96" I2C (0x3C) |
| Sensor detak jantung | MAX30102 (0x57) |
| Input | 2 push button, sensor sentuh TTP223 |
| Output | Buzzer pasif |
| Daya | LiPo 3,7 V 500 mAh + modul TP4056 |

### Diagram blok

<p align="center"><img src="assets/blok-diagram.png" alt="Diagram blok sistem" width="640"></p>

### PCB

PCB dua layer berukuran 50 × 50 mm, dirancang di KiCad. Semua modul dipasang lewat header dan socket. PCB tidak memakai resistor maupun via.

<p align="center">
  <img src="assets/pcb-kosong-atas.png" width="230">
  <img src="assets/pcb-kosong-bawah.png" width="230">
</p>
<p align="center">
  <img src="assets/3d-atas.png" width="230">
  <img src="assets/3d-bawah.png" width="230">
</p>

### Pin yang dipakai

| Pin | Fungsi | Terhubung ke |
|---|---|---|
| GPIO1 | Sentuh | Keluaran TTP223 |
| GPIO3 | Tombol kiri | Push button ke GND |
| GPIO4 | Buzzer | Buzzer pasif (+) |
| GPIO8 | SDA | OLED dan MAX30102 |
| GPIO9 | SCL | OLED dan MAX30102 |
| GPIO10 | Tombol kanan | Push button ke GND |

Daya masuk lewat pin header `M+` dan `M-` dari keluaran modul TP4056. OLED memakai tegangan baterai, sedangkan MAX30102 dan TTP223 memakai 3,3 V dari pin 3V3.

## Cara kerja firmware

<p align="center"><img src="assets/flowchart.png" alt="Flowchart cara kerja alat" width="420"></p>

## Cara memakai

**Kontrol**

- Tombol kiri: layar sebelumnya. Tahan untuk kembali ke layar pertama.
- Tombol kanan: layar berikutnya. Tahan 2 detik untuk membuka web setup.
- Sensor sentuh: aksi di tiap layar, misalnya mulai ukur detak jantung atau lompat di game.

**Web setup**

1. Tahan tombol kanan 2 detik.
2. Sambungkan HP ke WiFi `Kalaprana` (sandi `kalaprana`).
3. Buka `http://192.168.4.1`.
4. Atur jam, alarm, WiFi, dan pengaturan lain, lalu keluar dengan menekan tombol di jam.

**Ukur detak jantung:** buka layar kedua, tempel sensor ke ujung jari dengan tekanan ringan, diam, lalu sentuh sekali.

## Build firmware

1. Pasang VS Code dan ekstensi **PlatformIO IDE**.
2. Buka folder `firmware/`.
3. Colok USB dan tekan **Upload**. Library terunduh otomatis.
4. Jika port tidak muncul, tahan tombol BOOT saat mencolok USB.

Di Windows dengan nama pengguna berspasi, build bisa gagal dengan `CreateProcess: No such file or directory`. Jalankan `setx PLATFORMIO_CORE_DIR C:\pio`, lalu buka ulang VS Code.

## Catatan baterai

Modul TP4056 bawaan mengisi dengan arus 1 A (resistor Rprog 1,2 kΩ), setara 2C untuk baterai 500 mAh. Ganti Rprog dengan 2,4 kΩ agar arus sekitar 500 mA.

## Isi repositori

```
.
├── assets/          foto, render 3D, dan diagram
├── KalaPrana PCB/   proyek KiCad (skematik dan PCB)
├── firmware/        proyek PlatformIO
│   ├── src/         kode program
│   ├── include/     konfigurasi dan header
│   └── web/         halaman web setup
└── README.md
```
