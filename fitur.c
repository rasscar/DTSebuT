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
