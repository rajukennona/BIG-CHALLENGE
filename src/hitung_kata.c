
#include "hitung_kata.h"

/* Menginisialisasi kumpulan kata */
void initWordList(WordList *list) {
    list->items = NULL;
    list->size = 0;
    list->capacity = 0;
}

/* Membebaskan seluruh memori kumpulan kata */
void freeWordList(WordList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->items[i].text);
    }

    free(list->items);

    list->items = NULL;
    list->size = 0;
    list->capacity = 0;
}

/* Menambahkan kata atau menghitung frekuensinya */
void addOrCountWord(WordList *list, const char *word) {

    /* 1. Periksa apakah kata sudah ada */
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->items[i].text, word) == 0) {
            list->items[i].frequency++;
            return;
        }
    }

    /* 2. Perbesar kapasitas jika daftar sudah penuh */
    if (list->size == list->capacity) {
        int newCapacity;

        if (list->capacity == 0) {
            newCapacity = 10;
        } else {
            newCapacity = list->capacity * 2;
        }

        Word *newItems = realloc(
            list->items,
            newCapacity * sizeof(Word)
        );

        if (newItems == NULL) {
            printf("Gagal mengalokasikan memori!\n");
            return;
        }

        list->items = newItems;
        list->capacity = newCapacity;
    }

    /* 3. Salin kata baru ke dalam memori */
    int length = strlen(word);

    list->items[list->size].text = malloc(length + 1);

    if (list->items[list->size].text == NULL) {
        printf("Gagal mengalokasikan memori untuk kata!\n");
        return;
    }

    strcpy(list->items[list->size].text, word);

    /* 4. Simpan informasi kata */
    list->items[list->size].length = length;
    list->items[list->size].frequency = 1;

    /* 5. Tambahkan jumlah kata unik */
    list->size++;
}
