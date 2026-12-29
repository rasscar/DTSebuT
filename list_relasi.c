#include "adt.h"

/* I.S. U boleh NULL.
   F.S. Mengembalikan true jika lagu dengan ID tersebut ada di playlist U. */
bool inPlaylist(addressUser U, int id)
{
    addressUserFav F = U ? U->userFavAdd : NULL;
    while (F && F->laguAdd->idLagu != id) {
        F = F->next;
    }
    return F != NULL;
}

/* I.S. U dan L menunjuk ke pengguna dan lagu yang valid.
   F.S. Jika berhasil, relasi masuk di akhir dan star naik satu. */
bool addToFav(addressUser U, addressLagu L)
{
    if (!U || !L || L->star == MAX_NILAI_INT || inPlaylist(U, L->idLagu)) {
        return false;
    }

    addressUserFav F = (addressUserFav)malloc(sizeof *F);
    if (!F) {
        return false;
    }

    addressUserFav *tautan = &U->userFavAdd;
    addressUserFav sebelumnya = NULL;
    while (*tautan) {
        sebelumnya = *tautan;
        tautan = &sebelumnya->next;
    }
    F->laguAdd = L;
    F->prev = sebelumnya;
    F->next = NULL;
    *tautan = F;
    L->star++;
    return true;
}
