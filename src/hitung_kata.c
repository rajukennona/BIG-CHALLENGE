#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "hitung_kata.h"

#define MAKS_BARIS 8192

void inisialisasi_data_frekuensi(DataFrekuensi *data)
{
    memset(data, 0, sizeof(DataFrekuensi));
}

static void tambah_kata(DataFrekuensi *data, const char *kata, int panjang)
{
    int idx, i;
    DataHuruf *h;

    idx = kata[0] - 'a';
    h = &data->huruf[idx];

    for (i = 0; i < h->jumlah; i++) {
        if (strcmp(h->daftar[i].teks, kata) == 0) {
            h->daftar[i].frek++;
            return;
        }
    }

    if (h->jumlah >= MAKS_KATA) {
        return;
    }

    strcpy(h->daftar[h->jumlah].teks, kata);
    h->daftar[h->jumlah].frek = 1;
    h->daftar[h->jumlah].panjang = panjang;
    h->jumlah++;
    data->total++;
}

int proses_file_teks(const char *nama_file, DataFrekuensi *data)
{
    FILE *fp;
    char baris[MAKS_BARIS];
    char *token;
    int i, panjang;

    fp = fopen(nama_file, "r");
    if (fp == NULL) {
        printf("File '%s' tidak bisa dibuka.\n", nama_file);
        return 0;
    }

    inisialisasi_data_frekuensi(data);

    while (fgets(baris, sizeof(baris), fp) != NULL) {

        for (i = 0; baris[i] != '\0'; i++) {
            if (isalpha((unsigned char)baris[i])) {
                baris[i] = (char)tolower((unsigned char)baris[i]);
            } else {
                baris[i] = ' ';
            }
        }

        token = strtok(baris, " ");
        while (token != NULL) {
            panjang = (int)strlen(token);
            if (panjang >= MIN_PANJANG_KATA && panjang <= MAKS_PANJANG) {
                tambah_kata(data, token, panjang);
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);
    return 1;
}