#include "adt.h"
#include "input.h"

/* I.S. Daftar pengguna boleh kosong dan username valid.
   F.S. Mengembalikan pengguna dengan username tersebut atau NULL. */
addressUser findUser(addressUser head, const char *username)
{
    while (head && strcmp(head->username, username) != 0) {
        head = head->nextUser;
    }
    return head;
}

/* I.S. Daftar pengguna boleh kosong dan id berisi ID pengguna.
   F.S. Mengembalikan pengguna dengan ID tersebut atau NULL. */
addressUser findUserById(addressUser head, int id)
{
    while (head && head->userId != id) {
        head = head->nextUser;
    }
    return head;
}

/* I.S. Semua argumen teks berterminator NUL.
   F.S. Mengembalikan pengguna lepas dengan playlist kosong atau NULL jika gagal. */
addressUser createUser(int id, const char *username, const char *pass,
                       const char *nama, const char *tipe)
{
    if (id <= 0 || !teksValid(username, MAX_SHORT) || !teksValid(pass, MAX_SHORT) ||
        !teksValid(nama, MAX_STR) || !teksValid(tipe, MAX_TIPE)) {
        return NULL;
    }

    addressUser U = (addressUser)malloc(sizeof *U);
    if (U) {
        U->userId = id;
        strcpy(U->username, username);
        strcpy(U->pass, pass);
        strcpy(U->nama, nama);
        strcpy(U->tipeAkun, tipe);
        U->userFavAdd = NULL;
        U->nextUser = NULL;
        U->prevUser = NULL;
    }
    return U;
}
