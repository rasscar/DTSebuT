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
