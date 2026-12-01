
#ifndef HITUNG_KATA_H
#define HITUNG_KATA_H

#include "big_challenge.h"

/* Menginisialisasi kumpulan kata */
void initWordList(WordList *list);

/* Membebaskan memori kumpulan kata */
void freeWordList(WordList *list);

/* Menambahkan kata atau menghitung frekuensinya */
void addOrCountWord(WordList *list, const char *word);

#endif
