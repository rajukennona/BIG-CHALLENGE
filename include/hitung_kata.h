#ifndef HITUNG_KATA_H
#define HITUNG_KATA_H

#include "wordlib.h"

#define MIN_PANJANG_KATA 4

void inisialisasi_data_frekuensi(DataFrekuensi *data);
int proses_file_teks(const char *nama_file, DataFrekuensi *data);

#endif