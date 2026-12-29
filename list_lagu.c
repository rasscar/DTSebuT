#include "adt.h"
#include "input.h"

/* I.S. Katalog boleh kosong dan id berisi ID lagu.
   F.S. Mengembalikan lagu dengan ID tersebut atau NULL. */
addressLagu findLagu(addressLagu head, int id)
{
    while (head && head->idLagu != id) {
        head = head->nextLagu;
    }
    return head;
}

/* I.S. Data lagu berupa string berterminator NUL.
   F.S. Mengembalikan lagu lepas yang valid atau NULL jika gagal. */
addressLagu createLagu(int id, const char *judul, const char *penyanyi,
                       const char *genre, int durasi)
{
    if (id <= 0 || durasi <= 0 || !teksValid(judul, MAX_STR) ||
        !teksValid(penyanyi, MAX_STR) || !teksValid(genre, MAX_SHORT)) {
        return NULL;
    }

    addressLagu L = (addressLagu)malloc(sizeof *L);
    if (L) {
        L->idLagu = id;
        strcpy(L->judul, judul);
        strcpy(L->penyanyi, penyanyi);
        strcpy(L->genre, genre);
        L->durasi = durasi;
        L->star = 0;
        L->nextLagu = NULL;
        L->nodeRating = NULL;
    }
    return L;
}

/* I.S. Semua head dan root valid. L merupakan lagu lepas milik pemanggil.
   F.S. true jika L masuk ke katalog dan kedua indeks; jika false, data tidak berubah. */
bool addLagu(addressLagu *head, addressBST *root, addressGenre *genres,
             addressPenyanyi *penyanyi, addressLagu L)
{
    if (!L || L->nextLagu || L->nodeRating || bstSearch(*root, L->idLagu)) {
        return false;
    }

    addressGenre genreBaru = NULL;
    addressPenyanyi penyanyiBaru = NULL;
    addressLaguRef refGenre = NULL;
    addressLaguRef refPenyanyi = NULL;
    addressGenre g = findGenre(*genres, L->genre);
    addressPenyanyi p = findPenyanyi(*penyanyi, L->penyanyi);

    if (!g) {
        g = addGenre(&genreBaru, L->genre);
    }
    if (!p) {
        p = addPenyanyi(&penyanyiBaru, L->penyanyi);
    }
    if (g && p && addLaguRef(&refGenre, L) && addLaguRef(&refPenyanyi, L)) {
        *root = bstInsert(*root, L);
    }
    if (!L->nodeRating) {
        free(refGenre);
        free(refPenyanyi);
        free(genreBaru);
        free(penyanyiBaru);
        return false;
    }

    refGenre->next = g->LaguAdd;
    g->LaguAdd = refGenre;
    refPenyanyi->next = p->laguAdd;
    p->laguAdd = refPenyanyi;
    if (genreBaru) {
        genreBaru->next = *genres;
        *genres = genreBaru;
    }
    if (penyanyiBaru) {
        penyanyiBaru->next = *penyanyi;
        *penyanyi = penyanyiBaru;
    }

    addressLagu *akhir = head;
    while (*akhir) {
        akhir = &(*akhir)->nextLagu;
    }
    *akhir = L;
    return true;
}

/* I.S. Katalog boleh kosong.
   F.S. Mengembalikan jumlah lagu. */
size_t countLagu(addressLagu head)
{
    size_t jumlah = 0;
    for (addressLagu L = head; L; L = L->nextLagu) {
        jumlah++;
    }
    return jumlah;
}

/* I.S. L valid.
   F.S. Satu baris detail lagu ditampilkan. */
void tampilLagu(addressLagu L)
{
    printf("[%d] %s - %s | %s | %d:%02d | disimpan %d | diputar %d\n",
           L->idLagu, L->judul, L->penyanyi, L->genre, L->durasi / 60,
           L->durasi % 60, L->star, L->nodeRating ? L->nodeRating->jumlahDiputar : 0);
}

/* I.S. Katalog boleh kosong.
   F.S. Seluruh lagu tampil sesuai urutan penambahan. */
void tampilLaguAll(addressLagu head)
{
    if (!head) {
        puts("Katalog lagu kosong.");
    }
    for (addressLagu L = head; L; L = L->nextLagu) {
        tampilLagu(L);
    }
}

/* I.S. Semua indeks serta relasi yang mengacu ke lagu sudah dibebaskan.
   F.S. Semua lagu dilepas dan *head menjadi NULL. */
void freeLagu(addressLagu *head)
{
    while (*head) {
        addressLagu lama = *head;
        *head = lama->nextLagu;
        free(lama);
    }
}
