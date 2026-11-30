#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "biner.h"

#define BATAS_PANJANG 50

/* negatif jika a di depan b: frek, panjang, lalu abjad */
static int bandingkan_kata(const DataKata *a, const DataKata *b) {
    if (a->frek != b->frek)
        return (a->frek > b->frek) ? -1 : 1;
    if (a->panjang != b->panjang)
        return (a->panjang > b->panjang) ? -1 : 1;
    return strcmp(a->teks, b->teks);
}

/* insertion sort satu huruf */
static void urutkan_huruf(DataHuruf *h) {
    int i, j;
    DataKata kunci;

    for (i = 1; i < h->jumlah; i++) {
        kunci = h->daftar[i];
        j = i - 1;
        while (j >= 0 && bandingkan_kata(&h->daftar[j], &kunci) > 0) {
            h->daftar[j + 1] = h->daftar[j];
            j--;
        }
        h->daftar[j + 1] = kunci;
    }
}

static int baca_header_huruf(FILE *f, char *abjad, int *jumlah) {
    if (fread(abjad, sizeof(char), 1, f) != 1) return 0;
    if (fread(jumlah, sizeof(int), 1, f) != 1) return 0;
    if (*jumlah < 0 || *jumlah > MAKS_KATA) return 0;
    return 1;
}

static int baca_satu_kata(FILE *f, char *teks, int *frek) {
    int panjang;

    if (fread(&panjang, sizeof(int), 1, f) != 1) return 0;
    if (panjang < 1 || panjang > BATAS_PANJANG) return 0;
    if (fread(teks, sizeof(char), (size_t)panjang, f) != (size_t)panjang)
        return 0;
    teks[panjang] = '\0';
    if (fread(frek, sizeof(int), 1, f) != 1) return 0;
    return 1;
}

int simpan_biner(DataFrekuensi *data, const char *nama_file) {
    FILE *f;
    int i, j, total, jumlah, panjang;
    char abjad;

    if (data == NULL || nama_file == NULL) return BINER_GAGAL;

    for (i = 0; i < 26; i++)
        urutkan_huruf(&data->huruf[i]);

    f = fopen(nama_file, "wb");
    if (f == NULL) return BINER_GAGAL;

    total = data->total;
    if (fwrite(&total, sizeof(int), 1, f) != 1) {
        fclose(f);
        return BINER_GAGAL;
    }

    for (i = 0; i < 26; i++) {
        abjad = (char)('a' + i);
        jumlah = data->huruf[i].jumlah;
        if (fwrite(&abjad, sizeof(char), 1, f) != 1 ||
            fwrite(&jumlah, sizeof(int), 1, f) != 1) {
            fclose(f);
            return BINER_GAGAL;
        }
        for (j = 0; j < jumlah; j++) {
            DataKata *k = &data->huruf[i].daftar[j];
            panjang = (int)strlen(k->teks);
            if (fwrite(&panjang, sizeof(int), 1, f) != 1 ||
                fwrite(k->teks, sizeof(char), (size_t)panjang, f)
                    != (size_t)panjang ||
                fwrite(&k->frek, sizeof(int), 1, f) != 1) {
                fclose(f);
                return BINER_GAGAL;
            }
        }
    }

    if (fclose(f) != 0) return BINER_GAGAL;
    return BINER_OK;
}

int tampilkan_top(const char *nama_file, int n) {
    FILE *f;
    int i, j, total, jumlah, frek;
    char abjad, teks[BATAS_PANJANG + 1];

    if (nama_file == NULL || n <= 0) return BINER_GAGAL;

    f = fopen(nama_file, "rb");
    if (f == NULL) return BINER_GAGAL;

    if (fread(&total, sizeof(int), 1, f) != 1) {
        fclose(f);
        return BINER_GAGAL;
    }

    for (i = 0; i < 26; i++) {
        if (!baca_header_huruf(f, &abjad, &jumlah)) {
            fclose(f);
            return BINER_GAGAL;
        }
        printf("%c {", abjad);
        for (j = 0; j < jumlah; j++) {
            /* tetap dibaca agar posisi baca benar */
            if (!baca_satu_kata(f, teks, &frek)) {
                fclose(f);
                return BINER_GAGAL;
            }
            if (j < n) {
                if (j > 0) printf(", ");
                printf("%s (%d)", teks, frek);
            }
        }
        printf("}\n");
    }

    printf("Total kata unik: %d\n", total);
    fclose(f);
    return BINER_OK;
}

int cari_kata(const char *nama_file, const char *kata) {
    FILE *f;
    int i, j, total, jumlah, frek, panjang;
    char abjad, teks[BATAS_PANJANG + 1], cari[BATAS_PANJANG + 1];

    if (nama_file == NULL || kata == NULL) return BINER_GAGAL;

    panjang = (int)strlen(kata);
    if (panjang < 1 || panjang > BATAS_PANJANG) {
        printf("Kata \"%s\" tidak ada.\n", kata);
        return BINER_TIDAK_ADA;
    }
    for (i = 0; i < panjang; i++)
        cari[i] = (char)tolower((unsigned char)kata[i]);
    cari[panjang] = '\0';

    f = fopen(nama_file, "rb");
    if (f == NULL) return BINER_GAGAL;

    if (fread(&total, sizeof(int), 1, f) != 1) {
        fclose(f);
        return BINER_GAGAL;
    }

    for (i = 0; i < 26; i++) {
        if (!baca_header_huruf(f, &abjad, &jumlah)) {
            fclose(f);
            return BINER_GAGAL;
        }
        for (j = 0; j < jumlah; j++) {
            if (!baca_satu_kata(f, teks, &frek)) {
                fclose(f);
                return BINER_GAGAL;
            }
            if (abjad == cari[0] && strcmp(teks, cari) == 0) {
                printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n",
                       teks, abjad, frek, j + 1);
                fclose(f);
                return BINER_OK;
            }
        }
    }

    printf("Kata \"%s\" tidak ada.\n", cari);
    fclose(f);
    return BINER_TIDAK_ADA;
}