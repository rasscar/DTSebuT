#ifndef INPUT_H
#define INPUT_H

#include "adt.h"

typedef enum {
    BARIS_OK,
    BARIS_PANJANG,
    BARIS_BERHENTI
} StatusBaris;

/* I.S. stream valid dan kapasitas out antara 2 dan MAX_NILAI_INT byte.
   F.S. Membaca satu baris tanpa akhir LF/CRLF, atau melaporkan panjang/akhir input. */
StatusBaris bacaBaris(FILE *stream, char *out, size_t kapasitas);

/* I.S. teks berupa string berterminator NUL atau NULL.
   F.S. true jika teks tidak kosong, tidak hanya spasi, dan muat di kapasitas. */
bool teksValid(const char *teks, size_t kapasitas);

/* I.S. teks dan nilai valid, dengan 0 <= min <= max.
   F.S. Menyimpan bilangan desimal dalam rentang jika valid. */
bool parseInt(const char *teks, int min, int max, int *nilai);

/* I.S. prompt valid. out punya ruang sesuai dengan kapasitas.
   F.S. Membaca teks dari stdin dan melaporkan apakah isinya valid. */
bool bacaTeks(const char *prompt, char *out, size_t kapasitas);

/* I.S. prompt dan nilai valid dengan 0 <= min <= max.
   F.S. Membaca bilangan dalam rentang dari stdin dan melaporkan hasilnya. */
bool bacaInt(const char *prompt, int min, int max, int *nilai);

#endif
