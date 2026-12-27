# SISTEM INVENTARIS TOKO BANGUNAN ITS

## 1. Deskripsi Aplikasi
Program ini merupakan aplikasi sederhana berbasis bahasa C yang digunakan untuk mengelola data inventaris barang pada Toko Bangunan ITS.

Aplikasi ini memiliki fitur untuk menambahkan, mengubah, menghapus, dan menampilkan data barang. Data disimpan menggunakan file teks agar tetap tersimpan meskipun program ditutup.

## 2. Daftar File

| Nama File | Fungsi |
|---|---|
| `finalprojectdasprog.c` | File utama program yang berisi kode bahasa C dan seluruh fungsi aplikasi. |
| `data_barang.txt` | File untuk menyimpan data inventaris barang. |
| `README.md` | File dokumentasi yang menjelaskan aplikasi dan cara penggunaannya. |

## 3. Format Data
Data barang disimpan dalam file `data_barang.txt` dengan format:

`Kelompok|Nama Barang|Deskripsi|Harga`

Contoh:
`Semen|Semen Gresik|Semen untuk konstruksi bangunan|65000`

## 4. Kelompok Barang
Aplikasi memiliki lima kelompok barang:
1. Semen
2. Cat
3. Keramik
4. Sanitasi
5. Elektronik

## 5. Fitur Aplikasi
- **Tambah Data (T):** Menambahkan barang baru ke inventaris.
- **Ubah Data (U):** Mengubah informasi barang yang sudah tersimpan.
- **Hapus Data (H):** Menghapus barang dari inventaris.
- **Tampilkan Data (I):** Menampilkan seluruh data barang berdasarkan kelompok.
- **Keluar (K):** Mengakhiri program.

## 6. Cara Menjalankan Program

1. Buka file kode program menggunakan Code::Blocks.
2. Pastikan file `data_barang.txt` tersedia.
3. Lakukan proses Compile & Run.
4. Program akan menampilkan menu utama.
5. Pilih menu sesuai kebutuhan dengan memasukkan huruf yang tersedia.

## 7. Teknologi yang Digunakan
- Bahasa pemrograman C.
- Code::Blocks sebagai IDE.
- File TXT sebagai media penyimpanan data.
