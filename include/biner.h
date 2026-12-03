#ifndef BINER_H
#define BINER_H

#include "wordlib.h"

#define BINER_OK         0   /* berhasil */
#define BINER_GAGAL     -1   /* gagal */
#define BINER_TIDAK_ADA  1   /* kata tidak ditemukan (cari_kata) */

/* simpan_biner: terima data (pointer) dan nama file, hasil int (kode di atas) */
int simpan_biner(DataFrekuensi *data, const char *nama_file);

/* tampilkan_top: terima nama file dan n, hasil int (kode di atas) */
int tampilkan_top(const char *nama_file, int n);

/* cari_kata: terima nama file dan kata, hasil int (kode di atas) */
int cari_kata(const char *nama_file, const char *kata);

#endif