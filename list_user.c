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
