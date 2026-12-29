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
