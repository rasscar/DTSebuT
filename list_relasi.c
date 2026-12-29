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
