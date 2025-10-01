# Sistem Antrean Pasien (C++)

Aplikasi CLI sederhana untuk mengelola antrean pasien menggunakan struktur data linked list & queue.

## Fitur (MVP)
- Tambah pasien (ID unik, Nama)
- Panggil pasien (dequeue) → input penyakit & biaya → simpan ke riwayat
- Lihat antrean & riwayat + total biaya

## Cara Menjalankan
```bash
g++ -O2 -std=c++17 src/main.cpp -o app && ./app
```

## Arsitektur Singkat
- `Pasien`: singly linked list untuk antrean (head/tail)
- `Riwayat`: singly linked list untuk histori (head/tail)
- Validasi ID unik di antrean *dan* riwayat

## Roadmap
- [ ] Simpan/muat data ke file `.csv`
- [ ] Unit test sederhana
- [ ] Mode admin (hapus entry riwayat)
- [ ] UI TUI (ncurses) / porting ke GUI (Qt)

## Lisensi
MIT
