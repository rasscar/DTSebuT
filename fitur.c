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
