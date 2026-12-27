
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 500

typedef struct {
    int kelompok;
    char nama[80];
    char deskripsi[150];
    long long harga;
} Barang;

Barang data[MAX];
int jumlah = 0;

char *kelompok[] = {
    "Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"
};

void inputTeks(char teks[], int ukuran) {
    fgets(teks, ukuran, stdin);
    teks[strcspn(teks, "\n")] = '\0';
}

int inputAngka() {
    char teks[100];
    char *akhir;
    long angka;

    fgets(teks, sizeof(teks), stdin);
    angka = strtol(teks, &akhir, 10);

    if (akhir == teks || *akhir != '\n' || angka < 0) {
        return -1;
    }

    return (int)angka;
}

long long inputHarga() {
    char teks[100];
    char *akhir;
    long long harga;

    while (1) {
        printf("Harga: Rp");
        inputTeks(teks, sizeof(teks));

        harga = strtoll(teks, &akhir, 10);

        if (akhir != teks && *akhir == '\0' && harga >= 0) {
            return harga;
        }

        printf("Harga tidak valid!\n");
    }
}

void simpanData() {
    FILE *file;
    int i;

    file = fopen("data_barang.txt", "w");

    if (file == NULL) {
        printf("File gagal dibuka!\n");
        return;
    }

    for (i = 0; i < jumlah; i++) {
        fprintf(file, "%s|%s|%s|%lld\n",
            kelompok[data[i].kelompok],
            data[i].nama,
            data[i].deskripsi,
            data[i].harga);
    }

    fclose(file);
}

void bacaData() {
    FILE *file;
    char baris[400];
    char namaKelompok[50];
    char nama[80];
    char deskripsi[150];
    long long harga;
    int i;

    file = fopen("data_barang.txt", "r");

    if (file == NULL) {
        return;
    }

    while (fgets(baris, sizeof(baris), file) != NULL) {
        if (sscanf(baris, "%49[^|]|%79[^|]|%149[^|]|%lld",
            namaKelompok, nama, deskripsi, &harga) == 4) {

            for (i = 0; i < 5; i++) {
                if (strcmp(namaKelompok, kelompok[i]) == 0) {
                    if (jumlah < MAX) {
                        data[jumlah].kelompok = i;
                        strcpy(data[jumlah].nama, nama);
                        strcpy(data[jumlah].deskripsi, deskripsi);
                        data[jumlah].harga = harga;
                        jumlah++;
                    }
                    break;
                }
            }
        }
    }

    fclose(file);
}

int pilihKelompok() {
    int pilihan;

    printf("\nPilih Kelompok:\n");

    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, kelompok[i]);
    }

    printf("Pilihan: ");
    pilihan = inputAngka();

    if (pilihan < 1 || pilihan > 5) {
        printf("Pilihan tidak valid!\n");
        return -1;
    }

    return pilihan - 1;
}

void tambahData() {
    int pilihan;

    if (jumlah >= MAX) {
        printf("Data sudah penuh!\n");
        return;
    }

    printf("\n=== TAMBAH DATA ===\n");

    pilihan = pilihKelompok();

    if (pilihan == -1) {
        return;
    }

    data[jumlah].kelompok = pilihan;

    printf("Nama barang: ");
    inputTeks(data[jumlah].nama, 80);

    printf("Deskripsi: ");
    inputTeks(data[jumlah].deskripsi, 150);

    data[jumlah].harga = inputHarga();

    jumlah++;
    simpanData();

    printf("Data berhasil ditambahkan!\n");
}

void tampilkanData() {
    int i, j;

    printf("\n=== DAFTAR INVENTARIS ===\n");

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    for (i = 0; i < 5; i++) {
        printf("\n=== %s ===\n", kelompok[i]);
        j = 0;

        for (int k = 0; k < jumlah; k++) {
            if (data[k].kelompok == i) {
                j++;

                printf("Nomor     : %d\n", k + 1);
                printf("Nama      : %s\n", data[k].nama);
                printf("Deskripsi : %s\n", data[k].deskripsi);
                printf("Harga     : Rp%lld\n", data[k].harga);
                printf("-------------------------\n");
            }
        }

        if (j == 0) {
            printf("Belum ada barang.\n");
        }
    }
}

int pilihBarang() {
    int nomor;

    tampilkanData();

    if (jumlah == 0) {
        return -1;
    }

    printf("\nMasukkan nomor barang: ");
    nomor = inputAngka();

    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor tidak valid!\n");
        return -1;
    }

    return nomor - 1;
}

void ubahData() {
    int nomor, pilihan;

    printf("\n=== UBAH DATA ===\n");

    nomor = pilihBarang();

    if (nomor == -1) {
        return;
    }

    printf("\n1. Ubah nama\n");
    printf("2. Ubah deskripsi\n");
    printf("3. Ubah harga\n");
    printf("Pilihan: ");

    pilihan = inputAngka();

    switch (pilihan) {
        case 1:
            printf("Nama baru: ");
            inputTeks(data[nomor].nama, 80);
            break;

        case 2:
            printf("Deskripsi baru: ");
            inputTeks(data[nomor].deskripsi, 150);
            break;

        case 3:
            data[nomor].harga = inputHarga();
            break;

        default:
            printf("Pilihan tidak valid!\n");
            return;
    }

    simpanData();
    printf("Data berhasil diubah!\n");
}

void hapusData() {
    int nomor, i;
    char konfirmasi[10];

    printf("\n=== HAPUS DATA ===\n");

    nomor = pilihBarang();

    if (nomor == -1) {
        return;
    }

    printf("Yakin ingin menghapus? (y/n): ");
    inputTeks(konfirmasi, sizeof(konfirmasi));

    if (strcmp(konfirmasi, "y") == 0 ||
        strcmp(konfirmasi, "Y") == 0) {

        for (i = nomor; i < jumlah - 1; i++) {
            data[i] = data[i + 1];
        }

        jumlah--;
        simpanData();

        printf("Data berhasil dihapus!\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}

void menuUtama() {
    char pilihan[20];

    do {
        printf("\n================================\n");
        printf("       TOKO BANGUNAN ITS\n");
        printf("       SISTEM INVENTARIS\n");
        printf("================================\n");
        printf("T. Tambah Data\n");
        printf("U. Ubah Data\n");
        printf("H. Hapus Data\n");
        printf("I. Tampilkan Data\n");
        printf("K. Keluar\n");
        printf("================================\n");

        printf("Pilih menu: ");
        inputTeks(pilihan, sizeof(pilihan));

        if (strcmp(pilihan, "T") == 0 ||
            strcmp(pilihan, "t") == 0) {
            tambahData();
        }
        else if (strcmp(pilihan, "U") == 0 ||
                 strcmp(pilihan, "u") == 0) {
            ubahData();
        }
        else if (strcmp(pilihan, "H") == 0 ||
                 strcmp(pilihan, "h") == 0) {
            hapusData();
        }
        else if (strcmp(pilihan, "I") == 0 ||
                 strcmp(pilihan, "i") == 0) {
            tampilkanData();
        }
        else if (strcmp(pilihan, "K") == 0 ||
                 strcmp(pilihan, "k") == 0) {
            printf("Terima kasih!\n");
        }
        else {
            printf("Pilihan tidak tersedia!\n");
        }

    } while (strcmp(pilihan, "K") != 0 &&
             strcmp(pilihan, "k") != 0);
}

int main() {
    bacaData();
    menuUtama();

    return 0;
}

