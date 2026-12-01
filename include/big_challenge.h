
#ifndef BIG_CHALLENGE_H
#define BIG_CHALLENGE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Struktur untuk menyimpan satu kata */
typedef struct {
    char *text;
    int length;
    int frequency;
} Word;

/* Struktur untuk kumpulan kata */
typedef struct {
    Word *items;
    int size;
    int capacity;
} WordList;

#endif
