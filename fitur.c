#include "adt.h"

/* I.S. root boleh NULL.
   F.S. Menambah counter BST satu kali untuk id yang ditemukan dan menampilkan hasil. */
void playLagu(addressBST root, int id)
{
    addressBST node = bstSearch(root, id);
    if (!node) {
        puts("Lagu tidak ditemukan.");
    } else if (node->jumlahDiputar == MAX_NILAI_INT) {
        puts("Penghitung putar sudah mencapai batas.");
    } else {
        node->jumlahDiputar++;
        printf("Memutar %s - %s | diputar %d kali\n",
               node->lagu->judul, node->lagu->penyanyi, node->jumlahDiputar);
    }
}

/* I.S. Katalog boleh kosong.
   F.S. Menampilkan lagu dengan star terbesar jika ada yang pernah disimpan. */
void tampilPalingBanyakDisimpan(addressLagu head)
{
    addressLagu terbaik = NULL;
    for (addressLagu L = head; L; L = L->nextLagu) {
        if (L->star > 0 && (!terbaik || L->star > terbaik->star)) {
            terbaik = L;
        }
    }
    if (terbaik) {
        tampilLagu(terbaik);
    } else {
        puts("Belum ada lagu yang disimpan.");
    }
}

/* I.S. Katalog dan daftar genre konsisten; U boleh NULL.
   F.S. Menampilkan lagu yang belum disimpan dari genre lagu favorit U. */
void rekomendasi(addressLagu head, addressGenre genres, addressUser U)
{
    addressLagu favorit = NULL;
    for (addressUserFav F = U ? U->userFavAdd : NULL; F; F = F->next) {
        if (!favorit || F->laguAdd->star > favorit->star) {
            favorit = F->laguAdd;
        }
    }
    if (!head || !favorit) {
        puts("Simpan lagu untuk mendapatkan rekomendasi.");
        return;
    }
    addressGenre g = findGenre(genres, favorit->genre);
    printf("Rekomendasi genre %s\n", favorit->genre);
    bool ada = false;
    for (addressLaguRef ref = g ? g->LaguAdd : NULL; ref; ref = ref->next) {
        if (!inPlaylist(U, ref->lagu->idLagu)) {
            tampilLagu(ref->lagu);
            ada = true;
        }
    }
    if (!ada) {
        puts("Belum ada lagu lain dalam genre tersebut.");
    }
}

/* I.S. state valid dan 1 <= batas <= 0xffffffff.
   F.S. Memperbarui state dan mengembalikan indeks acak pada [0, batas). */
static size_t indeksAcak(unsigned long *state, size_t batas)
{
    const unsigned long maksimum = 0xffffffffUL;
    const unsigned long ambang = maksimum - maksimum % (unsigned long)batas;
    do {
        *state = (1664525UL * *state + 1013904223UL) & maksimum;
    } while (*state >= ambang);
    return (size_t)(*state % (unsigned long)batas);
}

/* I.S. U boleh NULL. seed menentukan urutan acak.
   F.S. Urutan acak ditampilkan dan tautan playlist tetap seperti semula. */
void shufflePlaylist(addressUser U, unsigned int seed)
{
    size_t n = countPlaylist(U);
    if (n < 2) {
        tampilPlaylistUser(U);
        return;
    }

    addressLagu *lagu = (addressLagu *)calloc(n, sizeof *lagu);
    if (!lagu) {
        puts("Memori untuk mengacak playlist tidak cukup.");
        return;
    }

    size_t i = 0;
    for (addressUserFav F = U->userFavAdd; F; F = F->next) {
        lagu[i++] = F->laguAdd;
    }
    unsigned long state = seed;
    for (size_t sisa = n; sisa > 1; sisa--) {
        size_t j = indeksAcak(&state, sisa);
        addressLagu tmp = lagu[sisa - 1];
        lagu[sisa - 1] = lagu[j];
        lagu[j] = tmp;
    }
    for (i = 0; i < n; i++) {
        printf("%zu. ", i + 1);
        tampilLagu(lagu[i]);
    }
    free(lagu);
}

/* I.S. a dan b menunjuk pada elemen array addressBST.
   F.S. Membandingkan jumlah putar menurun, lalu ID lagu menaik. */
static int bandingBST(const void *a, const void *b)
{
    addressBST A = *(const addressBST *)a;
    addressBST B = *(const addressBST *)b;
    if (A->jumlahDiputar != B->jumlahDiputar) {
        return A->jumlahDiputar > B->jumlahDiputar ? -1 : 1;
    }
    return (A->idLagu > B->idLagu) - (A->idLagu < B->idLagu);
}

/* I.S. root dan head menggambarkan katalog yang sama. U boleh NULL.
   F.S. Menampilkan paling banyak lima lagu yang belum disimpan oleh U. */
static void tampilTopPutar(addressBST root, addressLagu head, addressUser U)
{
    size_t n = countLagu(head);
    if (n == 0) {
        puts("Katalog lagu kosong.");
        return;
    }
    addressBST *nodes = (addressBST *)calloc(n, sizeof *nodes);
    if (!nodes) {
        puts("Memori untuk menampilkan trending tidak cukup.");
        return;
    }

    size_t jumlahNode = 0;
    collectBST(root, nodes, &jumlahNode);
    qsort(nodes, jumlahNode, sizeof *nodes, bandingBST);
    size_t tampil = 0;
    for (size_t i = 0; i < jumlahNode && tampil < 5; i++) {
        if (!inPlaylist(U, nodes[i]->idLagu)) {
            tampil++;
            printf("%zu. ", tampil);
            tampilLagu(nodes[i]->lagu);
        }
    }
    if (tampil == 0) {
        puts("Tidak ada lagu lain di katalog.");
    }
    free(nodes);
}

/* I.S. root dan head menggambarkan katalog yang sama.
   F.S. Menampilkan paling banyak lima lagu menurut jumlah putar. */
void tampilTrending5(addressBST root, addressLagu head)
{
    tampilTopPutar(root, head, NULL);
}

/* I.S. root dan head menggambarkan katalog yang sama; U boleh NULL.
   F.S. Menampilkan sampai lima lagu populer yang belum disimpan oleh U. */
void tampilPopulerBelumDisimpan(addressBST root, addressLagu head, addressUser U)
{
    tampilTopPutar(root, head, U);
}

/* I.S. A dan B boleh NULL.
   F.S. Menampilkan lagu yang muncul di kedua playlist. */
void tampilLaguSama(addressUser A, addressUser B)
{
    size_t jumlah = 0;
    for (addressUserFav F = A ? A->userFavAdd : NULL; F; F = F->next) {
        if (inPlaylist(B, F->laguAdd->idLagu)) {
            tampilLagu(F->laguAdd);
            jumlah++;
        }
    }
    printf("Total lagu yang sama: %zu\n", jumlah);
}

/* I.S. A dan B boleh NULL.
   F.S. Mengembalikan jumlah lagu yang muncul di kedua playlist. */
size_t countIntersection(addressUser A, addressUser B)
{
    size_t jumlah = 0;
    for (addressUserFav F = A ? A->userFavAdd : NULL; F; F = F->next) {
        if (inPlaylist(B, F->laguAdd->idLagu)) {
            jumlah++;
        }
    }
    return jumlah;
}
