#include "adt.h"

typedef struct {
    addressLagu lagu;
    double skor;
    bool genreSama;
    bool penyanyiSama;
    int disimpanTop;
} Kandidat;

/* I.S. U boleh NULL dan kapasitas out minimal MAX_STR.
   F.S. Menyimpan nilai genre atau penyanyi terbanyak, dengan urutan playlist sebagai pemecah seri. */
static void nilaiDominan(addressUser U, char *out, bool pakaiGenre)
{
    size_t terbanyak = 0;
    addressUserFav awal = U ? U->userFavAdd : NULL;
    out[0] = '\0';
    for (addressUserFav A = awal; A; A = A->next) {
        const char *nilai = pakaiGenre ? A->laguAdd->genre : A->laguAdd->penyanyi;
        size_t jumlah = 0;
        for (addressUserFav B = awal; B; B = B->next) {
            const char *lain = pakaiGenre ? B->laguAdd->genre : B->laguAdd->penyanyi;
            if (strcmp(nilai, lain) == 0) {
                jumlah++;
            }
        }
        if (jumlah > terbanyak) {
            terbanyak = jumlah;
            strcpy(out, nilai);
        }
    }
}

/* I.S. U boleh NULL dan kapasitas out minimal MAX_STR.
   F.S. out berisi genre dominan atau string kosong. */
void getGenreDominan(addressUser U, char *out)
{
    nilaiDominan(U, out, true);
}

/* I.S. U boleh NULL dan kapasitas out minimal MAX_STR.
   F.S. out berisi penyanyi dominan atau string kosong. */
void getPenyanyiDominan(addressUser U, char *out)
{
    nilaiDominan(U, out, false);
}

/* I.S. top menampung maxN pengguna, nTop valid dan 0 <= maxN <= MAX_USERS.
   F.S. top berisi pengguna lain dengan irisan positif, terurut dari irisan terbesar. */
void getTopUsers(addressUser head, addressUser active, addressUser top[],
                 int *nTop, int maxN)
{
    size_t nilai[MAX_USERS];
    *nTop = 0;
    if (!active || maxN <= 0 || maxN > MAX_USERS) {
        return;
    }

    for (addressUser U = head; U; U = U->nextUser) {
        size_t irisan = U == active ? 0 : countIntersection(active, U);
        if (irisan > 0) {
            int posisi = 0;
            while (posisi < *nTop &&
                   (nilai[posisi] > irisan ||
                    (nilai[posisi] == irisan && top[posisi]->userId < U->userId))) {
                posisi++;
            }
            if (posisi < maxN) {
                if (*nTop < maxN) {
                    (*nTop)++;
                }
                for (int i = *nTop - 1; i > posisi; i--) {
                    top[i] = top[i - 1];
                    nilai[i] = nilai[i - 1];
                }
                top[posisi] = U;
                nilai[posisi] = irisan;
            }
        }
    }
}

/* I.S. L valid dan top memuat nTop pengguna.
   F.S. Mengembalikan jumlah pengguna di top yang menyimpan L. */
int countSavedByTop(addressLagu L, addressUser top[], int nTop)
{
    int jumlah = 0;
    for (int i = 0; i < nTop; i++) {
        if (inPlaylist(top[i], L->idLagu)) {
            jumlah++;
        }
    }
    return jumlah;
}
