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
