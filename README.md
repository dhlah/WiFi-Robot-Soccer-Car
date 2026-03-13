# 🚗 SOCCER-CAR-B — ESP32 Car Firmware

Firmware ESP32 untuk mobil RC berbasis WiFi dengan kontrol motor, lampu, dan buzzer melalui koneksi TCP socket.

---

## 📋 Deskripsi

SOCCER-CAR-B adalah firmware untuk kendali mobil RC menggunakan ESP32 yang beroperasi sebagai **WiFi Access Point (AP)**. Kendaraan menerima perintah dari controller eksternal melalui koneksi **TCP socket**, lalu mengeksekusi perintah gerak motor, lampu, dan buzzer secara real-time.

---

## 🔧 Hardware yang Dibutuhkan

| Komponen | Keterangan |
|---|---|
| ESP32 | Mikrokontroller utama |
| Motor DC (x2) | Motor kiri (FL) dan kanan (FR) |
| Motor Driver | Mendukung input PWM + DIR |
| Lampu/LED Eksternal | Dihubungkan ke `LAMP_PIN` |
| Buzzer | Buzzer pasif (mendukung `tone()`) |
| LED Builtin | Indikator status koneksi |

---

## 📌 Konfigurasi Pin

| Pin | GPIO | Fungsi |
|---|---|---|
| `PWM_FL` | 13 | PWM Motor Kiri |
| `DIR_FL` | 15 | Arah Motor Kiri |
| `PWM_FR` | 12 | PWM Motor Kanan |
| `DIR_FR` | 14 | Arah Motor Kanan |
| `LAMP_PIN` | 4 | Lampu Kendaraan |
| `BUZZER_PIN` | 5 | Buzzer |
| `LED_PIN` | LED_BUILTIN (2) | Indikator Koneksi |

---

## 📡 Konfigurasi Jaringan

| Parameter | Nilai |
|---|---|
| WiFi Mode | Access Point (AP) |
| SSID | `SOCCER-CAR-B` |
| Password | `12345678` |
| Server IP | `192.168.4.2` |
| Port | `3141` |
| Protokol | TCP Socket |

> **Catatan:** ESP32 membuat jaringan WiFi sendiri. Controller (server) harus terhubung ke AP ini dan mendengarkan di IP `192.168.4.2:3141`.

---

## 🎮 Perintah Kontrol

Perintah dikirim sebagai **satu karakter ASCII** melalui koneksi TCP:

| Karakter | Aksi |
|---|---|
| `F` | Maju (*Forward*) |
| `G` | Mundur (*Backward*) |
| `L` | Belok Kiri (*Left*) |
| `R` | Belok Kanan (*Right*) |
| `S` | Berhenti (*Stop*) |
| `M` | Aktifkan Buzzer (nada 900 Hz) |
| `Q` | Matikan Buzzer |
| `O` | Toggle Lampu ON/OFF |

---

## 💡 Indikator LED

| Kondisi | Perilaku LED |
|---|---|
| Terhubung ke server | LED **menyala terus** |
| Tidak terhubung | LED **berkedip** setiap 400ms |

---

## 🔊 Sinyal Buzzer

| Kondisi | Bunyi |
|---|---|
| **Startup** | Dua nada naik (800 Hz → 1200 Hz) |
| **Terhubung** | Dua nada tinggi (1500 Hz → 2000 Hz) |
| **Terputus** | Dua nada turun (500 Hz → 300 Hz) |

---

## 🔄 Alur Kerja Firmware

```
Boot
 └─► Inisialisasi Pin & Motor Stop
 └─► Buzzer Startup
 └─► WiFi AP aktif
 └─► Coba koneksi ke server (loop hingga berhasil)

Loop
 └─► Cek status koneksi
      ├─► Jika baru terhubung  → Buzzer Connect + LED ON
      ├─► Jika baru terputus   → Buzzer Disconnect + LED Blink
      └─► Jika terputus        → Reconnect otomatis
 └─► Baca karakter dari TCP
 └─► Eksekusi perintah motor/buzzer/lampu
```

---

## ⚙️ Kecepatan Motor

Kecepatan motor dikontrol dengan nilai PWM tetap:

```cpp
#define SPEED 230  // Range: 0–255
```

Ubah nilai `SPEED` untuk menyesuaikan kecepatan kendaraan.

---

## 🚀 Cara Upload

1. Install [Arduino IDE](https://www.arduino.cc/en/software) atau PlatformIO
2. Install board **ESP32** via Board Manager
3. Pilih board: **ESP32 Dev Module**
4. Hubungkan ESP32 via USB
5. Upload sketch

### Library yang Diperlukan

Library berikut sudah bawaan Arduino ESP32 core, tidak perlu install manual:
- `WiFi.h`
- `tone()` / `noTone()`

---

## 📝 Lisensi

Proyek ini bersifat open-source. Bebas digunakan dan dimodifikasi sesuai kebutuhan.
