#ifndef WORDLIB_H
#define WORDLIB_H

#define MAKS_KATA     12000   /* kapasitas kata per huruf */
#define MAKS_PANJANG  50      /* panjang kata maksimal */

/* satu kata */
typedef struct {
    char teks[MAKS_PANJANG + 1];
    int frek;
    int panjang;
} DataKata;

/* semua kata dengan satu huruf awal */
typedef struct {
    DataKata daftar[MAKS_KATA];
    int jumlah;
} DataHuruf;

/* seluruh data, huruf[0] = a ... huruf[25] = z */
typedef struct {
    DataHuruf huruf[26];
    int total;
} DataFrekuensi;

#endif