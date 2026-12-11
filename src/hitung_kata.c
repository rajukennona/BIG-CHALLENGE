#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "hitung_kata.h"

#define MAKS_BARIS 65536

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

static void proses_teks(DataFrekuensi *data, char *teks)
{
    int i, panjang;
    char *token;

    for (i = 0; teks[i] != '\0'; i++) {
        if (isalpha((unsigned char)teks[i])) {
            teks[i] = (char)tolower((unsigned char)teks[i]);
        } else {
            teks[i] = ' ';
        }
    }
    token = strtok(teks, " ");
    while (token != NULL) {
        panjang = (int)strlen(token);
        if (panjang >= MIN_PANJANG_KATA && panjang <= MAKS_PANJANG) {
            tambah_kata(data, token, panjang);
        }
        token = strtok(NULL, " ");
    }
}

int proses_file_teks(const char *nama_file, DataFrekuensi *data)
{
    FILE *fp;
    static char baris[MAKS_BARIS];
    char *p, *tag;
    int mode = 0; /* 0 di luar, 1 dalam url, 2 dalam title, 3 dalam body */

    fp = fopen(nama_file, "r");
    if (fp == NULL) {
        printf("File '%s' tidak bisa dibuka.\n", nama_file);
        return 0;
    }
    inisialisasi_data_frekuensi(data);

    while (fgets(baris, sizeof(baris), fp) != NULL) {
        p = baris;
        while (*p != '\0') {
            tag = strchr(p, '<');
            if (tag == NULL) {
                if (mode == 3) proses_teks(data, p);
                break;
            }
            *tag = '\0';
            if (mode == 3) proses_teks(data, p);
            p = tag + 1;

            if (strncmp(p, "url>", 4) == 0)         { mode = 1; p += 4; }
            else if (strncmp(p, "/url>", 5) == 0)   { mode = 0; p += 5; }
            else if (strncmp(p, "title>", 6) == 0)  { mode = 2; p += 6; }
            else if (strncmp(p, "/title>", 7) == 0) { mode = 0; p += 7; }
            else if (strncmp(p, "body>", 5) == 0)   { mode = 3; p += 5; }
            else if (strncmp(p, "/body>", 6) == 0)  { mode = 0; p += 6; }
        }
    }
    fclose(fp);
    return 1;
}