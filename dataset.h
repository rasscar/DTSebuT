#ifndef DATASET_H
#define DATASET_H

#include "adt.h"

typedef struct {
    addressUser users;
    addressLagu lagu;
    addressBST katalog;
    addressGenre genres;
    addressPenyanyi penyanyi;
} Koleksi;

/* I.S. path valid dan koleksi telah diinisialisasi.
   F.S. Baris valid dimuat; true jika file selesai dibaca. Baris yang ditolak dilaporkan. */
bool muatDataset(const char *path, Koleksi *koleksi);

#endif
