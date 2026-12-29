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
