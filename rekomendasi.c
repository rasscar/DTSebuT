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

/* I.S. a dan b menunjuk pada elemen array Kandidat.
   F.S. Membandingkan skor menurun, lalu ID lagu menaik. */
static int bandingKandidat(const void *a, const void *b)
{
    const Kandidat *A = (const Kandidat *)a;
    const Kandidat *B = (const Kandidat *)b;
    if (A->skor != B->skor) {
        return A->skor > B->skor ? -1 : 1;
    }
    return (A->lagu->idLagu > B->lagu->idLagu) - (A->lagu->idLagu < B->lagu->idLagu);
}

/* I.S. Kepala daftar lagu dan pengguna boleh NULL; U boleh NULL.
   F.S. Menampilkan maksimal sepuluh rekomendasi beserta rincian skor. */
void rekomendasiBerbobot(addressLagu laguHead, addressUser userHead, addressUser U)
{
    if (!U || !U->userFavAdd) {
        puts("Simpan lagu untuk mendapatkan rekomendasi berbobot.");
        return;
    }

    addressUser top[10];
    int nTop;
    getTopUsers(userHead, U, top, &nTop, 10);
    if (nTop == 0 || !laguHead) {
        puts("Belum ada pengguna lain dengan playlist yang mirip.");
        return;
    }

    char genre[MAX_STR], penyanyi[MAX_STR];
    getGenreDominan(U, genre);
    getPenyanyiDominan(U, penyanyi);
    Kandidat *calon = (Kandidat *)calloc(countLagu(laguHead), sizeof *calon);
    if (!calon) {
        puts("Memori untuk membuat rekomendasi tidak cukup.");
        return;
    }

    size_t n = 0;
    for (addressLagu L = laguHead; L; L = L->nextLagu) {
        if (!inPlaylist(U, L->idLagu)) {
            int ir = countSavedByTop(L, top, nTop);
            if (ir > 0) {
                bool gm = strcmp(L->genre, genre) == 0;
                bool pm = strcmp(L->penyanyi, penyanyi) == 0;
                double skor = (30 * gm + 20 * pm + ((double)L->star + 5) * ir) / 10.0;
                calon[n].lagu = L;
                calon[n].skor = skor;
                calon[n].genreSama = gm;
                calon[n].penyanyiSama = pm;
                calon[n].disimpanTop = ir;
                n++;
            }
        }
    }

    qsort(calon, n, sizeof *calon, bandingKandidat);
    if (n == 0) {
        puts("Belum ada lagu baru dari pengguna yang mirip.");
    }
    for (size_t i = 0; i < n && i < 10; i++) {
        const Kandidat *k = &calon[i];
        printf("%zu. [%d] %s - %s | skor %.2f | genre sama: %s | penyanyi sama: %s"
               " | disimpan: %d dari %d pengguna teratas\n",
               i + 1, k->lagu->idLagu, k->lagu->judul, k->lagu->penyanyi, k->skor,
               k->genreSama ? "ya" : "tidak", k->penyanyiSama ? "ya" : "tidak",
               k->disimpanTop, nTop);
    }
    free(calon);
}
