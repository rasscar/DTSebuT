#include "adt.h"

/* I.S. root boleh NULL dan id berisi ID lagu.
   F.S. Mengembalikan node dengan ID tersebut atau NULL. */
addressBST bstSearch(addressBST root, int id)
{
    while (root && root->idLagu != id) {
        root = id < root->idLagu ? root->left : root->right;
    }
    return root;
}

/* I.S. L valid, nodeRating NULL, dan root boleh NULL.
   F.S. Mengembalikan root. Pada keberhasilan, nodeRating menunjuk ke node baru. */
addressBST bstInsert(addressBST root, addressLagu L)
{
    addressBST *tautan = &root;
    while (*tautan && (*tautan)->idLagu != L->idLagu) {
        if (L->idLagu < (*tautan)->idLagu) {
            tautan = &(*tautan)->left;
        } else {
            tautan = &(*tautan)->right;
        }
    }

    if (!*tautan) {
        addressBST node = (addressBST)malloc(sizeof *node);
        if (node) {
            node->idLagu = L->idLagu;
            node->jumlahDiputar = 0;
            node->lagu = L;
            node->left = NULL;
            node->right = NULL;
            *tautan = node;
            L->nodeRating = node;
        }
    }
    return root;
}

/* I.S. arr cukup untuk semua node dan *n adalah indeks awal yang valid.
   F.S. Referensi node ditambahkan secara inorder dan *n diperbarui. */
void collectBST(addressBST root, addressBST *arr, size_t *n)
{
    if (root) {
        collectBST(root->left, arr, n);
        arr[*n] = root;
        (*n)++;
        collectBST(root->right, arr, n);
    }
}

/* I.S. root boleh NULL.
   F.S. Menampilkan isi BST menurut urutan ID. */
void bstInorder(addressBST root)
{
    if (root) {
        bstInorder(root->left);
        tampilLagu(root->lagu);
        bstInorder(root->right);
    }
}

/* I.S. root valid dan lagu yang dirujuk tiap node masih hidup.
   F.S. Semua node BST dilepas, nodeRating dikosongkan, dan *root menjadi NULL. */
void freeBST(addressBST *root)
{
    if (*root) {
        freeBST(&(*root)->left);
        freeBST(&(*root)->right);
        (*root)->lagu->nodeRating = NULL;
        free(*root);
        *root = NULL;
    }
}
