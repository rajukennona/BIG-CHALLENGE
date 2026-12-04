#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hitung_kata.h"
#include "biner.h"

#define NAMA_FILE_BINER "frekuensi.bin"
#define MAKS_INPUT_BARIS 512

static DataFrekuensi data_global;

static void bersihkan_sisa_baris(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int baca_pilihan_menu(int *pilihan) {
    char buf[MAKS_INPUT_BARIS];
    char ekstra;
    int nilai;

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }

    if (strchr(buf, '\n') == NULL) {
        bersihkan_sisa_baris();
    }

    if (sscanf(buf, " %d %c", &nilai, &ekstra) != 1) {
        return 0;
    }

    if (nilai < 1 || nilai > 4) {
        return 0;
    }

    *pilihan = nilai;
    return 1;
}

static int baca_angka_n(int *n) {
    char buf[MAKS_INPUT_BARIS];
    char ekstra;
    int nilai;

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }

    if (strchr(buf, '\n') == NULL) {
        bersihkan_sisa_baris();
    }

    if (sscanf(buf, " %d %c", &nilai, &ekstra) != 1) {
        return 0;
    }

    if (nilai <= 0 || nilai > 20) {
        return 0;
    }

    *n = nilai;
    return 1;
}

static int pastikan_tersimpan(int *sudah_disimpan) {
    if (!(*sudah_disimpan)) {
        printf("Data belum disimpan ke file biner. Menyimpan otomatis ke %s...\n", NAMA_FILE_BINER);
        if (simpan_biner(&data_global, NAMA_FILE_BINER) != BINER_OK) {
            printf("Gagal menyimpan file biner.\n");
            return 0;
        }
        *sudah_disimpan = 1;
        printf("Berhasil disimpan ke %s.\n", NAMA_FILE_BINER);
    }
    return 1;
}

int main(void) {
    char nama_file_input[MAKS_INPUT_BARIS];
    int pilihan;
    int sudah_disimpan = 0;
    int jalan = 1;

    printf("Masukkan nama file input (txt): ");
    if (fgets(nama_file_input, sizeof(nama_file_input), stdin) == NULL) {
        printf("Input nama file gagal.\n");
        return 1;
    }
    nama_file_input[strcspn(nama_file_input, "\r\n")] = '\0';

    if (nama_file_input[0] == '\0') {
        printf("Nama file tidak boleh kosong.\n");
        return 1;
    }

    if (!proses_file_teks(nama_file_input, &data_global)) {
        return 1;
    }

    while (jalan) {
        printf("\nMenu:\n");
        printf("1) Simpan luaran dalam file binari\n");
        printf("2) Tampilkan kata teratas (1 - 20)\n");
        printf("3) Cari kata\n");
        printf("4) Selesai\n");
        printf("Pilihan anda: ");

        if (!baca_pilihan_menu(&pilihan)) {
            printf("Pilihan tidak valid. Masukkan angka 1 sampai 4.\n");
            continue;
        }

        if (pilihan == 1) {
            if (simpan_biner(&data_global, NAMA_FILE_BINER) == BINER_OK) {
                sudah_disimpan = 1;
                printf("Berhasil menyimpan data ke %s.\n", NAMA_FILE_BINER);
            } else {
                printf("Gagal menyimpan data ke %s.\n", NAMA_FILE_BINER);
            }
        } else if (pilihan == 2) {
            int n;
            if (!pastikan_tersimpan(&sudah_disimpan)) {
                continue;
            }
            printf("Masukkan nilai n (1 - 20): ");
            if (!baca_angka_n(&n)) {
                printf("Nilai n tidak valid. Masukkan angka antara 1 sampai 20.\n");
                continue;
            }
            if (tampilkan_top(NAMA_FILE_BINER, n) != BINER_OK) {
                printf("Gagal menampilkan data dari %s.\n", NAMA_FILE_BINER);
            }
        } else if (pilihan == 3) {
            char kata_cari[MAKS_INPUT_BARIS];
            if (!pastikan_tersimpan(&sudah_disimpan)) {
                continue;
            }
            printf("Masukkan kata yang dicari: ");
            if (fgets(kata_cari, sizeof(kata_cari), stdin) == NULL) {
                printf("Input kata gagal.\n");
                continue;
            }
            kata_cari[strcspn(kata_cari, "\r\n")] = '\0';
            cari_kata(NAMA_FILE_BINER, kata_cari);
        } else if (pilihan == 4) {
            jalan = 0;
        }
    }

    printf("Program selesai\n");
    return 0;
}